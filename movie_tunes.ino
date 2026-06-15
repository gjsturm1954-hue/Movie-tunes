/*
 * Movie Tunes - Arduino Project
 * Plays different movie theme songs when button is pressed
 * 
 * Hardware:
 * - Button on pin 3 (with INPUT_PULLUP)
 * - Buzzer on pin 8
 * - LCD (optional, for display)
 */

#include <LiquidCrystal.h>
#include "pitches.h"
#include "startrek.h"

// ===== PIN DEFINITIONS =====
const int buttonPin = 3;      // Button input pin
const int buzzerPin = 8;      // Buzzer output pin

// ===== LCD PIN DEFINITIONS (if using LCD) =====
// Uncomment and adjust if using an LCD display
// const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 6, d7 = 7;
// LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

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
  
  // Uncomment if using LCD
  // lcd.begin(16, 2);
  // lcd.print("Movie Tunes");
  // delay(2000);
  // lcd.clear();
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
  // Update LCD or Serial with current track
  Serial.print("Now playing track: ");
  Serial.println(track);
  
  // Uncomment if using LCD
  // lcd.clear();
  // switch(track) {
  //   case 0:
  //     lcd.print("Imperial March");
  //     break;
  //   case 1:
  //     lcd.print("Star Wars");
  //     break;
  //   case 2:
  //     lcd.print("Star Trek");
  //     break;
  // }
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
