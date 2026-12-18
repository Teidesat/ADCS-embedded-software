from collections import deque
import queue
import threading
import time

import dearpygui.dearpygui as dpg
import serial

# --- CONFIGURATION ---
SERIAL_PORT = "COM4"  # Change to '/dev/ttyUSB0' or '/dev/ttyACM0' on Linux/Mac
BAUD_RATE = 9600      # Match this to your device's baud rate
OUTPUT_FILE = "serial_output.txt"
MAX_POINTS = 300      # Rolling window of samples shown on the graph
# ---------------------

sample_queue: queue.Queue[list[float]] = queue.Queue()
stop_event = threading.Event()


def parse_numeric_columns(raw_line: str) -> list[float]:
    """Split comma-separated values and parse numeric fields (skips non-float fields like NMEA)."""
    values: list[float] = []
    for part in raw_line.split(","):
        token = part.strip()
        if not token:
            continue
        try:
            values.append(float(token))
        except ValueError:
            # Skip non-numeric fields such as NMEA sentences appended at the end of a row
            continue
    return values


def serial_reader_thread() -> None:
    print(f"Connecting to {SERIAL_PORT} at {BAUD_RATE} baud...")
    try:
        with serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=0.2) as ser, \
             open(OUTPUT_FILE, "a", encoding="utf-8") as file:

            print(f"Connected! Logging data to '{OUTPUT_FILE}'. Close the window or press Ctrl+C to stop.")

            while not stop_event.is_set():
                line = ser.readline()
                if not line:
                    continue

                decoded_line = line.decode("utf-8", errors="ignore").strip()
                if not decoded_line:
                    continue

                timestamp = time.strftime("%Y-%m-%d %H:%M:%S")
                log_entry = f"[{timestamp}] {decoded_line}\n"

                print(log_entry, end="")
                file.write(log_entry)
                file.flush()

                nums = parse_numeric_columns(decoded_line)
                if nums:
                    sample_queue.put(nums)

    except serial.SerialException:
        print(f"\nSerial Error: Could not open port {SERIAL_PORT}. Is it plugged in or used by another app?")
    finally:
        stop_event.set()


def main() -> None:
    reader = threading.Thread(target=serial_reader_thread, daemon=True)
    reader.start()

    dpg.create_context()

    x_history: deque[int] = deque(maxlen=MAX_POINTS)
    y_series: list[deque[float]] = []
    series_tags: list[str] = []
    sample_index = 0

    with dpg.window(label="Serial Live Plot", tag="main_window"):
        dpg.add_text(f"Port: {SERIAL_PORT} | Log: {OUTPUT_FILE}")
        with dpg.plot(label="Comma-Separated Values", height=-1, width=-1):
            dpg.add_plot_legend()
            dpg.add_plot_axis(dpg.mvXAxis, label="Sample #", tag="x_axis")
            dpg.add_plot_axis(dpg.mvYAxis, label="Value", tag="y_axis")

    dpg.create_viewport(title="Serial Graph Monitor", width=900, height=600)
    dpg.setup_dearpygui()
    dpg.show_viewport()
    dpg.set_primary_window("main_window", True)

    try:
        while dpg.is_dearpygui_running() and not stop_event.is_set():
            updated = False

            while True:
                try:
                    values = sample_queue.get_nowait()
                except queue.Empty:
                    break

                updated = True
                sample_index += 1
                x_history.append(sample_index)

                # Dynamically create a line series for each numeric column seen
                while len(y_series) < len(values):
                    col_idx = len(y_series)
                    tag = f"series_col_{col_idx}"
                    padded = deque([0.0] * max(0, len(x_history) - 1), maxlen=MAX_POINTS)
                    y_series.append(padded)
                    series_tags.append(tag)
                    dpg.add_line_series(
                        [],
                        [],
                        label=f"Value {col_idx + 1}",
                        parent="y_axis",
                        tag=tag,
                    )

                for col_idx, deque_vals in enumerate(y_series):
                    val = values[col_idx] if col_idx < len(values) else deque_vals[-1] if deque_vals else 0.0
                    deque_vals.append(val)

            if updated and x_history:
                x_list = list(x_history)
                for col_idx, tag in enumerate(series_tags):
                    dpg.set_value(tag, [x_list, list(y_series[col_idx])])

            dpg.render_dearpygui_frame()
    except KeyboardInterrupt:
        print("\nLogging stopped by user.")
    finally:
        stop_event.set()
        reader.join(timeout=1.5)
        dpg.destroy_context()
        print("Exited cleanly.")


if __name__ == "__main__":
    main()