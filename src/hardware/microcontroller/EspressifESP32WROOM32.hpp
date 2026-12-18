#pragma once

class EspressifESP32WROOM32 {
    private:
        unsigned long int previousTimeMicros = 0;
        float deltatime;
        const float clockFrequency = 160;
        static const int baudRate = 9600;
        int timestamp;

    public:
        void begin(const int clockFrequency, const bool pauseExecution = false); // remove bool parameter?
        void update();
        
        int getClockFrequency() const;
        float getTimestamp() const;
        float getDeltaTime() const; // miliseconds
        float getTemperature() const; // celsius
};