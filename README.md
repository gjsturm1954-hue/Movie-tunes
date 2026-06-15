# Movie Tunes 🎵

An Arduino project that plays different movie theme songs when a button is pressed, with I2C LCD display support.

## Features

- **Button-controlled track selection**: Press the button to cycle through different movie themes
- **I2C LCD Display**: 16x2 display showing current track (address: 0x27)
- **Multiple theme support**: Currently includes Star Trek, Star Wars, and Imperial March
- **Adjustable tempo**: Easily modify playback speed
- **Easy to expand**: Add new themes by creating new header files

## Hardware Required

- Arduino (Uno, Nano, etc.)
- Push button
- Buzzer/Piezo speaker
- I2C LCD Display (16x2, address 0x27)
- Resistors (if needed for button debouncing)

## Pinout

| Component | Arduino Pin |
|-----------|------------|
| Button    | Pin 3      |
| Buzzer    | Pin 8      |
| I2C LCD SDA | A4 (Uno) / SDA (Nano) |
| I2C LCD SCL | A5 (Uno) / SCL (Nano) |

## I2C LCD Connection

Connect your I2C LCD display:
- **GND** → Arduino GND
- **VCC** → Arduino 5V
- **SDA** → Arduino A4 (or SDA pin)
- **SCL** → Arduino A5 (or SCL pin)

## Libraries Required

Before uploading, install this library in Arduino IDE:
1. Go to **Sketch → Include Library → Manage Libraries**
2. Search for and install:
   - `LiquidCrystal_I2C` by Frank de Brabander

## How to Use

1. Install the `LiquidCrystal_I2C` library
2. Upload the `movie_tunes.ino` sketch to your Arduino
3. Press the button to play tracks in sequence
4. The LCD will display the current track name
5. Each press advances to the next track (cycles back to first after the last)

## File Structure

```
movie-tunes/
├── movie_tunes.ino      # Main Arduino sketch (I2C LCD version)
├── pitches.h            # Note frequency definitions (C0-B8)
├── startrek.h           # Star Trek theme note sequences
└── README.md            # This file
```

## Star Trek Theme

The Star Trek theme is fully implemented! It plays the classic opening motif:
- G G G G G G G C G E G C G G G G

### How it Works
- `startrek_melody[]` contains the note frequencies
- `startrek_durations[]` contains the timing for each note
- The `playStarTrek()` function in `movie_tunes.ino` plays these sequences

## Troubleshooting

### LCD Not Displaying
1. **Check I2C Address**: Run an I2C scanner sketch to verify your LCD address
   - If different from 0x27, edit this line in `movie_tunes.ino`:
   ```cpp
   LiquidCrystal_I2C lcd(0x27, 16, 2);  // Change 0x27 to your address
   ```
2. **Check connections**: Verify SDA/SCL are connected to correct pins
3. **Adjust contrast**: Some I2C LCDs have a potentiometer on the back - adjust it
4. **Install library**: Make sure `LiquidCrystal_I2C` is installed

### Finding Your I2C Address
If you don't know your I2C address, upload this sketch:
```cpp
#include <Wire.h>

void setup() {
  Serial.begin(9600);
  Wire.begin();
  Serial.println("I2C Scanner");
}

void loop() {
  for(uint8_t i = 1; i < 127; i++){
    Wire.beginTransmission(i);
    if(Wire.endTransmission() == 0){
      Serial.print("Found I2C device at 0x");
      Serial.println(i, HEX);
    }
  }
  delay(5000);
}
```

## Adding New Themes

To add a new movie theme:

1. Create a new `.h` file (e.g., `jaws.h`)
2. Define your melody array with note frequencies:
   ```cpp
   int jaws_melody[] = {NOTE_E4, NOTE_F4, NOTE_E4, ...};
   ```
3. Define a durations array matching the melody length:
   ```cpp
   int jaws_durations[] = {8, 8, 4, ...};
   ```
4. Define a note count:
   ```cpp
   int jaws_note_count = sizeof(jaws_melody) / sizeof(jaws_melody[0]);
   ```
5. Include it in `movie_tunes.ino`:
   ```cpp
   #include "jaws.h"
   ```
6. Update `totalTracks` constant:
   ```cpp
   const int totalTracks = 4;  // Was 3, now 4
   ```
7. Add a new case in the `playTrack()` function:
   ```cpp
   case 3:
     playJaws();
     break;
   ```
8. Add a new case in `updateDisplay()`:
   ```cpp
   case 3:
     lcd.print("Now Playing:");
     lcd.setCursor(0, 1);
     lcd.print("Jaws");
     Serial.println("Now playing track: Jaws");
     break;
   ```
9. Create the play function:
   ```cpp
   void playJaws() {
     for (int i = 0; i < jaws_note_count; i++) {
       int noteDuration = tempo / jaws_durations[i];
       tone(buzzerPin, jaws_melody[i], noteDuration);
       delay(noteDuration * 1.3);
       noTone(buzzerPin);
     }
   }
   ```

## Customization

### Adjust Tempo
Change the `tempo` variable in `movie_tunes.ino`:
```cpp
int tempo = 300;  // Lower = faster (e.g., 200), Higher = slower (e.g., 400)
```

### Change LCD Address
If your I2C address is different:
```cpp
LiquidCrystal_I2C lcd(0x27, 16, 2);  // Change 0x27 to your address (e.g., 0x3F)
```

## Note Frequencies

The `pitches.h` file includes frequency definitions for two octaves (C4-B8):
- C4 = 262 Hz
- C5 = 523 Hz
- etc.

Find all note frequencies in `pitches.h`.

## Resources

- Arduino Tone Library: https://www.arduino.cc/reference/en/language/functions/advanced-io/tone/
- LiquidCrystal_I2C Library: https://github.com/johnwason/LiquidCrystal_I2C
- MIDI Note Frequencies: https://en.wikipedia.org/wiki/MIDI_tuning
- Arduino Song Projects: https://github.com/robsoncouto/arduino-songs
- Online MIDI to Arduino Converter: https://www.codebender.com/sketch:113645

## TODO / Next Steps

- [ ] Add full Star Wars theme
- [ ] Add full Imperial March theme
- [ ] Add Jaws theme
- [ ] Add button debouncing improvements
- [ ] Add volume control via potentiometer
- [ ] Add LED effects synchronized with music
- [ ] Create a song editor web interface

## License

MIT License - Feel free to modify and share!

## Author

Created: 2026
GitHub: @gjsturm1954-hue
