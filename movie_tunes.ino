/*
 * Movie Tunes - Arduino Project
 * Plays different movie theme songs when button is pressed
 * 
 * Hardware:
 * - Button on pin 3 (with INPUT_PULLUP)
 * - Buzzer on pin 8
 * - I2C LCD Display (16x2) on SDA/SCL pins (0x27 address)
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "pitches.h"
#include "startrek.h"

// ===== PIN DEFINITIONS =====
const int buttonPin = 3;      // Button input pin
const int buzzerPin = 8;      // Buzzer output pin

// ===== I2C LCD SETUP =====
// Initialize the LCD with I2C address 0x27, 16 columns, 2 rows
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ===== STATE VARIABLES =====
int track = 0;                // Current track (0, 1, 2, etc.)
int lastButtonState = HIGH;   // Previous button state
const int totalTracks = 3;    // Total number of tracks

// ===== TEMPO =====
int tempo = 300;              // Tempo in milliseconds (adjust for faster/slower)

void setup() {
  // Initialize pins
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);
  
  // Initialize Serial (for debugging)
  Serial.begin(9600);
  
  // Initialize I2C LCD
  lcd.init();                   // Initialize the LCD
  lcd.backlight();              // Turn on the backlight
  
  // Display welcome message
  lcd.print("Movie Tunes");
  lcd.setCursor(0, 1);
  lcd.print("Press button...");
  delay(3000);
  
  // Clear display
  lcd.clear();
  updateDisplay();
}

void loop() {
  int buttonState = digitalRead(buttonPin);

  // Detect button press (transitions from HIGH to LOW due to INPUT_PULLUP)
  if (buttonState == LOW && lastButtonState == HIGH) {
    // Button pressed!
    track++;
    if (track >= totalTracks) {
      track = 0;  // Loop back to first track
    }
    
    // Update display and play track
    updateDisplay();
    playTrack(track);
    
    delay(500);  // Debounce delay
  }
  
  lastButtonState = buttonState;
}

void updateDisplay() {
  // Clear the display
  lcd.clear();
  
  // Display current track on LCD
  switch(track) {
    case 0:
      lcd.print("Now Playing:");
      lcd.setCursor(0, 1);
      lcd.print("Imperial March");
      Serial.println("Now playing track: Imperial March");
      break;
    case 1:
      lcd.print("Now Playing:");
      lcd.setCursor(0, 1);
      lcd.print("Star Wars");
      Serial.println("Now playing track: Star Wars Theme");
      break;
    case 2:
      lcd.print("Now Playing:");
      lcd.setCursor(0, 1);
      lcd.print("Star Trek");
      Serial.println("Now playing track: Star Trek");
      break;
  }
}

void playTrack(int trackNum) {
  switch(trackNum) {
    case 0:
      playImperialMarch();
      break;
    case 1:
      playStarWarsTheme();
      break;
    case 2:
      playStarTrek();
      break;
  }
}

// ===== MUSIC FUNCTIONS =====

void playStarTrek() {
  // Play the Star Trek theme
  for (int i = 0; i < startrek_note_count; i++) {
    int noteDuration = tempo / startrek_durations[i];
    
    // Play the note
    tone(buzzerPin, startrek_melody[i], noteDuration);
    
    // Wait for note to finish plus a small pause
    int pauseBetweenNotes = noteDuration * 1.3;
    delay(pauseBetweenNotes);
    
    // Stop the buzzer
    noTone(buzzerPin);
  }
}

void playImperialMarch() {
  // TODO: Add Imperial March notes here
  // For now, play a placeholder beep
  Serial.println("Playing: Imperial March");
  tone(buzzerPin, NOTE_G4, 500);
  delay(600);
  noTone(buzzerPin);
}

void playStarWarsTheme() {
  // TODO: Add Star Wars theme notes here
  // For now, play a placeholder beep
  Serial.println("Playing: Star Wars Theme");
  tone(buzzerPin, NOTE_G4, 300);
  delay(400);
  noTone(buzzerPin);
  delay(100);
  tone(buzzerPin, NOTE_G4, 300);
  delay(400);
  noTone(buzzerPin);
}
