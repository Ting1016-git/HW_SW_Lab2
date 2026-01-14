#include <Arduino.h>

// ============== PIN CONFIGURATION ==============
const int ANALOG_PIN_0 = 0;  // GPIO0
const int ANALOG_PIN_1 = 1;  // GPIO1
const int ANALOG_PIN_2 = 2;  // GPIO2

// ============== ADC PARAMETERS ==============
const float ADC_MAX = 4095.0;    // 12-bit ADC
const float REF_VOLTAGE = 3.3;   // Reference voltage

// ============== CALIBRATION ==============
// Adjust these values to calibrate each channel
// Formula: actual_voltage = (measured_voltage * factor) + offset
const float CAL_FACTOR_0 = 1.0;
const float CAL_FACTOR_1 = 1.0;
const float CAL_FACTOR_2 = 1.0;

const float CAL_OFFSET_0 = 0.0;
const float CAL_OFFSET_1 = 0.0;
const float CAL_OFFSET_2 = 0.0;

// ============== SETTINGS ==============
const int NUM_SAMPLES = 10;              // Samples for averaging
const unsigned long READ_INTERVAL = 500; // ms between readings

// ============== FUNCTION PROTOTYPES ==============
int readAnalogAverage(int pin);
float adcToVoltage(int adcValue, float factor, float offset);
void printHeader();
void printReadings(int adc0, int adc1, int adc2, float v0, float v1, float v2);

// ============== SETUP ==============
void setup() {
    Serial.begin(115200);
    
    // Wait for serial connection
    delay(2000);
    
    // Configure ADC
    analogReadResolution(12);
    analogSetAttenuation(ADC_11db);
    
    // Print startup info
    printHeader();
}

// ============== MAIN LOOP ==============
void loop() {
    // Read raw ADC values
    int adc0 = readAnalogAverage(ANALOG_PIN_0);
    int adc1 = readAnalogAverage(ANALOG_PIN_1);
    int adc2 = readAnalogAverage(ANALOG_PIN_2);
    
    // Convert to voltages
    float v0 = adcToVoltage(adc0, CAL_FACTOR_0, CAL_OFFSET_0);
    float v1 = adcToVoltage(adc1, CAL_FACTOR_1, CAL_OFFSET_1);
    float v2 = adcToVoltage(adc2, CAL_FACTOR_2, CAL_OFFSET_2);
    
    // Display
    printReadings(adc0, adc1, adc2, v0, v1, v2);
    
    delay(READ_INTERVAL);
}

// ============== FUNCTIONS ==============

int readAnalogAverage(int pin) {
    long sum = 0;
    for (int i = 0; i < NUM_SAMPLES; i++) {
        sum += analogRead(pin);
        delayMicroseconds(100);
    }
    return sum / NUM_SAMPLES;
}

float adcToVoltage(int adcValue, float factor, float offset) {
    float voltage = (adcValue / ADC_MAX) * REF_VOLTAGE;
    return (voltage * factor) + offset;
}

void printHeader() {
    Serial.println();
    Serial.println("========================================");
    Serial.println("   ESP32-C3 Triple Voltage Reader");
    Serial.println("========================================");
    Serial.println("Pins: GPIO0, GPIO1, GPIO2");
    Serial.println("ADC: 12-bit (0-4095) | Ref: 3.3V");
    Serial.println("========================================");
    Serial.println();
}

void printReadings(int adc0, int adc1, int adc2, float v0, float v1, float v2) {
    Serial.println("----------------------------------------");
    Serial.println("  Channel  |  ADC Raw  |  Voltage (V)");
    Serial.println("----------------------------------------");
    
    // Channel 0
    Serial.print("  GPIO0    |    ");
    if (adc0 < 1000) Serial.print(" ");
    if (adc0 < 100) Serial.print(" ");
    if (adc0 < 10) Serial.print(" ");
    Serial.print(adc0);
    Serial.print("   |    ");
    Serial.println(v0, 3);
    
    // Channel 1
    Serial.print("  GPIO1    |    ");
    if (adc1 < 1000) Serial.print(" ");
    if (adc1 < 100) Serial.print(" ");
    if (adc1 < 10) Serial.print(" ");
    Serial.print(adc1);
    Serial.print("   |    ");
    Serial.println(v1, 3);
    
    // Channel 2
    Serial.print("  GPIO2    |    ");
    if (adc2 < 1000) Serial.print(" ");
    if (adc2 < 100) Serial.print(" ");
    if (adc2 < 10) Serial.print(" ");
    Serial.print(adc2);
    Serial.print("   |    ");
    Serial.println(v2, 3);
    
    Serial.println("----------------------------------------");
    Serial.println();
}