#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

void setupDisplay();
void updateDisplay();
void logError(const char* message);

void displayVerificationStart();
void displaySensorResult(const char* sensorName, bool passed, bool isCritical);
void displayVerificationSummary(int failedCount, bool criticalFailed, const char* failedSensors);
void displaySystemHalted();

#endif