# Movie Tunes 🎵

An Arduino project that plays different movie theme songs when a button is pressed.

## Features

- **Button-controlled track selection**: Press the button to cycle through different movie themes
- **Multiple theme support**: Currently includes Star Trek, Star Wars, and Imperial March
- **LCD display support**: Optional LCD display to show current track (commented out)
- **Adjustable tempo**: Easily modify playback speed
- **Easy to expand**: Add new themes by creating new header files

## Hardware Required

- Arduino (Uno, Nano, etc.)
- Push button
- Buzzer/Piezo speaker
- Resistors (if needed for button debouncing)
- Optional: 16x2 LCD display

## Pinout

| Component | Arduino Pin |
|-----------|-------------|
| Button    | Pin 3       |
| Buzzer    | Pin 8       |

## How to Use

1. Upload the `movie_tunes.ino` sketch to your Arduino
2. Press the button to play tracks in sequence
3. Each press advances to the next track (cycles back to first after the last)

## File Structure

```
movie-tunes/
├── movie_tunes.ino      # Main Arduino sketch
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
6. Add a new case in the `playTrack()` function:
   ```cpp
   case 3:
     playJaws();
     break;
   ```
7. Create the play function:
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

### Enable LCD Display
1. Uncomment the LCD pin definitions at the top of `movie_tunes.ino`
2. Uncomment `lcd.begin(16, 2)` in `setup()`
3. Uncomment the LCD code in `updateDisplay()`
4. Adjust pin numbers to match your wiring

## Note Frequencies

The `pitches.h` file includes frequency definitions for two octaves (C4-B8):
- C4 = 262 Hz
- C5 = 523 Hz
- etc.

Find all note frequencies in `pitches.h`.

## Resources

- Arduino Tone Library: https://www.arduino.cc/reference/en/language/functions/advanced-io/tone/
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
