# Distance / Voice / Morse demo

The Arduino reads the ultrasonic ranger and sends distance to the browser as
`D,<centimeters>` lines at 9600 baud. The page also accepts the original sketch's
`Distance: <centimeters> cm` lines. The browser handles the computer microphone,
Portuguese speech recognition, point-cloud face, and visual Morse display.
The Grove Speaker is not used; the sketch produces no sound.

## Hardware

- Connect the Grove 1-pin Ultrasonic Ranger signal to D4.
- Connect the ranger to the Arduino's power and ground (a Grove shield makes
  the connections easier).
- Connect the Arduino to the computer over USB.

## Run

1. Upload the Arduino sketch with `pio run -e uno -t upload`.
2. Start a local web server from the project root, for example
   `python -m http.server 8000`.
3. Open `http://localhost:8000/web/` in Chrome or Edge.
4. Choose **Connect Arduino** and the Arduino's serial port.
5. Choose **Start microphone** and allow microphone access.
6. Select Portuguese (Portugal or Brazil), then speak. The word list accepts
   **olá**, **adeus**, and **boa** (case- and accent-insensitive). Matching
   words appear and are translated visually to Morse; other recognized words
   are reported as not in the list. Voice amplitude drives ripples and proximity
   increases face distortion.

The latest Arduino sketch must be uploaded to disable any previously installed
speaker behavior. If the page says **No serial data**, check that the board is
running a sketch that prints one of the distance formats above. **No echo**
means serial data is arriving, but the sensor is not returning a measurement.

The Arduino environment has no display or microphone input; both live on the
computer in this setup. Speech recognition support depends on the browser and
may process audio using its online speech service. Avoid speaking sensitive
content. Accented Portuguese characters remain in the transcript and are
converted to their base letters for Morse (for example, `ã` to `A` and `ç` to
`C`).

The word list filters text returned by the browser's speech recognizer. It does
not perform speech recognition offline; the browser recognition service still
requires network access.
