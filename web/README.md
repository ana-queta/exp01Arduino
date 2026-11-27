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
2. Start Live Server from the project root, or run
   `python -m http.server 5500`.
3. Open `http://localhost:5500/` in Chrome or Edge. The root page forwards to
   the app in `web/`.
4. Choose **Connect Arduino** and the Arduino's serial port.
5. Choose **Start microphone** and allow microphone access.
6. Select Portuguese (Portugal or Brazil), choose **Start microphone**, and
   allow access. Say one of the active words and pause briefly. Words are
   matched case- and accent-insensitively and shown in Morse.

The active vocabulary starts with **olá**, **adeus**, and **boa**. Add or remove
words in the page; the list is saved in this browser's local storage for this
site origin. `localhost` and `127.0.0.1` count as different origins, so use the
same address each time.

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
requires network access. If the page reports a speech-service network error,
the microphone meter may still work, but transcription will not.
