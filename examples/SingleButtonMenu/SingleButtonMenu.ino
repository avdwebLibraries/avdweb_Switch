/**
 * AVDWeb Switch Library usage for Single Button Menu
 *
 * (Detection Multiple Button press on single button.)
 *
 * Board: Arduino Nano
 * Button: IO 2 and GND
 *
 * Library: https://github.com/avdwebLibraries/avdweb_Switch
 *   Called "Switch" in Global Arduino Library Switch.
 *
 * Download Library Command:
 *  arduino-cli lib install switch
 *
 * Compile Command:
 *  arduino-cli compile --fqbn arduino:avr:nano arduino-nano_03-Switch-lib-multi-button
 *
 * Upload Command:
 *  arduino-cli upload -v -p /dev/ttyUSB0 --fqbn arduino:avr:nano arduino-nano_03-Switch-lib-multi-button
 */
#include <avdweb_Switch.h>

// --- Hardware Configuration ---
const byte buttonPin = 2; // Button connected between Pin 2 and GND
const byte ledPin = 13; // Built-in LED on Arduino Nano

// --- Library Initialization ---
Switch myButton = Switch(buttonPin);

// --- Multi-Click Tracking Variables ---
byte clickCount = 0;
uint32_t lastPushTime = 0;
const uint32_t clickWindow = 1200; // Max ms between clicks to be considered part of the same sequence

void setup()
{
    Serial.begin(9600);
    pinMode(ledPin, OUTPUT);
    digitalWrite(ledPin, LOW);

    // 1. Disable built-in doubleClick to prevent interference with manual N-click counting.
    // This allows pushed() to fire instantly for every valid press.
    myButton.doubleClickPeriod = 0;

    // 2. Configure long press threshold (e.g., 800ms)
    myButton.longPressPeriod = 800;
}

void loop()
{
    // 1. Poll the button continuously (non-blocking, takes ~20µs)
    myButton.poll();

    // 2. Handle Long Press independently
    // We only allow long press if it's the first click (clickCount <= 1) to avoid
    // conflicting with multi-click sequences (e.g., holding the 4th click).
    if (myButton.longPress() && clickCount <= 1) {
        Serial.println("Event: Long Press detected");
        // Add your long press action here

        // Reset counter so it doesn't trigger a "Single Click" when the button is finally released
        clickCount = 0;
    }

    // 3. Handle Raw Pushes for Click Counting
    // if (myButton.pushed()) {
    if (myButton.singleClick()) {
        // If this is the first click, or the time since the last click exceeded the window,
        // we start a new sequence.
        if (clickCount == 0 || (millis() - lastPushTime > clickWindow)) {
            clickCount = 1;
        } else {
            clickCount++;
        }
        lastPushTime = millis();
    }

    // 4. Evaluate Sequence when the timeout window expires
    if (clickCount > 0 && (millis() - lastPushTime > clickWindow)) {
        handleClickSequence(clickCount);

        // Reset for the next sequence
        clickCount = 0;
        lastPushTime = millis(); // Update this just in case
    }
}

/**
 * @brief Centralized, extensible handler for completed click sequences.
 * @param count The number of times the button was pressed in the sequence.
 *
 * To add new requirements (e.g., 5 times, 10 times), simply add a new 'case'
 * to this switch statement. No other code changes are required.
 */
void handleClickSequence(byte count)
{
    switch (count) {
    case 1:
        // Single press does not do much (intentionally left blank)
        break;

    case 2:
        Serial.println("Action: 2 times pressed (Double Click)");
        break;

    case 3:
        Serial.println("Action: 3 times pressed");
        break;

    case 4:
        Serial.println("Action: 4 times pressed");
        digitalWrite(ledPin, HIGH);
        break;

    case 8:
        Serial.println("Action: 8 times pressed");
        digitalWrite(ledPin, LOW);
        break;

    default:
        Serial.print("Action: ");
        Serial.print(count);
        Serial.println(" times pressed (No specific action defined)");
        break;
    }
}