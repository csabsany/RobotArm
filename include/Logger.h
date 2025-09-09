#include <Arduino.h>

enum LogLevel {
    LOG_INFO,
    LOG_WARN,
    LOG_ERROR
};

class Logger {
private:
    bool enabled;
    LogLevel level;

    const char* levelToString(LogLevel lvl) {
        switch(lvl) {
            case LOG_INFO:  return "INFO";
            case LOG_WARN:  return "WARN";
            case LOG_ERROR: return "ERROR";
            default:        return "LOG";
        }
    }

public:
    Logger(bool enable = true, LogLevel lvl = LOG_INFO) : enabled(enable), level(lvl) {}

    void setEnabled(bool enable) { enabled = enable; }
    void setLevel(LogLevel lvl) { level = lvl; }

    void print(const String& msg, LogLevel msgLevel = LOG_INFO) {
        if (!enabled || msgLevel < level) return;
        Serial.print("[");
        Serial.print(levelToString(msgLevel));
        Serial.print("] ");
        Serial.print(msg);
    }

    void println(const String& msg, LogLevel msgLevel = LOG_INFO) {
        if (!enabled || msgLevel < level) return;
        Serial.print("[");
        Serial.print(levelToString(msgLevel));
        Serial.print("] ");
        Serial.println(msg);
    }
};