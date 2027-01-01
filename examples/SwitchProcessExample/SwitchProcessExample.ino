/**
 * SwitchProcessExample
 *
 * Demonstrates how to feed a switch level into the library when the switch is
 * not read directly through Switch::poll(). Replace readExternalLevel() with
 * the read from an I/O expander such as a PCF8574 or from a shared bus.
 *
 * For this runnable example, a push button between pin 4 and GND stands in for
 * the external source, and the built-in LED on pin 13 reflects the switch state.
 */
#include "avdweb_Switch.h"

const byte buttonPin = 4; // external source stand-in, button to GND
const byte ledPin = 13; // built-in LED on many boards

// The constructor configures the pin; process() uses the level supplied below.
Switch externalButton = Switch(buttonPin);

byte readExternalLevel()
{
    // Replace this with e.g. return pcf.read(4); for a PCF8574 expander.
    return digitalRead(buttonPin);
}

void setup()
{
    Serial.begin(9600);
    pinMode(ledPin, OUTPUT);
    digitalWrite(ledPin, LOW);
}

void loop()
{
    // Call at least every 20 ms, just like poll().
    externalButton.process(readExternalLevel());

    if (externalButton.pushed()) {
        digitalWrite(ledPin, HIGH);
        Serial.println("pushed");
    }
    if (externalButton.released()) {
        digitalWrite(ledPin, LOW);
        Serial.println("released");
    }
    if (externalButton.longPress())
        Serial.println("longPress");
    if (externalButton.doubleClick())
        Serial.println("doubleClick");
    if (externalButton.singleClick())
        Serial.println("singleClick");
}
