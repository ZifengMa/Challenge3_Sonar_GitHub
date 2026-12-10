# Mini-Challenge 3 · Ultrasonic Scanning Radar

An Arduino UNO R4 WiFi turns an HC-SR04 ultrasonic sensor with an SG90 servo. At each scan angle, it times the returning echo to estimate distance and sends the angle, distance, and echo status over USB. The English-language Sonar Monitor plots recent echoes on a polar display and shows the live reading, scanner state, and connection diagnostics.

To try the display without hardware, select **Demo mode** in the [live Sonar Monitor](https://challenge3-sonar-viewer.splendidsun.chatgpt.site/).

## Team

- Aziz Alshammari
- Omar Boareki
- Turki Fayrouz
- Zifeng Ma

## Repository contents

| File | Purpose |
| --- | --- |
| [`docs/index.html`](docs/index.html) | Complete Sonar Monitor. The HTML, CSS, and JavaScript are in one file. GitHub Pages can serve it directly. |
| [`firmware/Challenge3_UNO_R4_WiFi/Challenge3_UNO_R4_WiFi.ino`](firmware/Challenge3_UNO_R4_WiFi/Challenge3_UNO_R4_WiFi.ino) | Arduino sketch for the physical scanner. Keep the sketch in its identically named folder. |
| [`assets/`](assets/) | Design overview, hardware signal flow, breadboard prototype photo, and firmware flow. |
| [`README.md`](README.md) | Setup, operation, troubleshooting, and publishing instructions. |

## System design

![Early design sheet showing three scanning approaches, the system loop, sketches, trade-offs, simulation, and the evaluation plan](assets/design-overview.jpg)

*Figure 1. Early design overview and evaluation plan.*

The design uses one servo-mounted sensor to cover a range of directions. Each scan step moves the servo, measures an echo, and sends the angle and distance to the computer for display. The design sheet shows a 0°–180° sweep in the concept model. The physical firmware commands **10°–170° in 5° steps** to leave clearance for the housing and cables.

## Hardware and wiring

![Hardware signal flow showing the active-low buttons, ultrasonic sensor, servo, green LED, and USB serial link](assets/hardware-signal-flow.jpg)

*Figure 2. Hardware signal flow for the UNO R4 WiFi build and the Uno R3 Wokwi model.*

The Serial Monitor block represents the USB data stream. The Arduino IDE can show the raw readings, and the Sonar Monitor uses the same stream to draw the sweep. Open one at a time so it can access the serial port.

Use an Arduino UNO R4 WiFi, an HC-SR04, an SG90 servo, two normally open momentary pushbuttons, a green LED, a 220 Ω resistor, jumper wires, and a USB data cable. Disconnect power while wiring. Follow the pin labels on the sensor and the signal/power markings for the servo.

| Component | Connection |
| --- | --- |
| HC-SR04 VCC | Arduino 5V |
| HC-SR04 GND | Common GND |
| HC-SR04 TRIG | Arduino D9 |
| HC-SR04 ECHO | Arduino D10 |
| SG90 signal | Arduino D6 |
| SG90 power | Regulated 5 V and common GND |
| **POWER** button | Arduino D2 and GND |
| **SCAN** button | Arduino D4 and GND |
| Green scanning LED | Arduino D7 through a 220 Ω resistor to the anode. Connect the cathode to GND. |

The Arduino uses its internal pull-ups for both buttons. Each button connects its input to GND when pressed. With a separate regulated 5 V servo supply, connect its negative terminal to Arduino GND and keep the two positive supply rails separate.

### Breadboard prototype

![Breadboard prototype with the Arduino UNO R4 WiFi, HC-SR04, SG90, two pushbuttons, and a green LED](assets/breadboard-prototype.jpg)

*Figure 3. Breadboard prototype on the bench, with the sensor, servo, and controls visible.*

Use the wiring table to identify the pin assignments when reproducing the prototype.

## Firmware flow and serial output

![Firmware flowchart showing button debouncing, scan-state checks, echo timing, distance classification, and the repeat loop](assets/firmware-flow.jpg)

*Figure 4. Arduino firmware flow from standby through scanning, echo measurement, and USB reporting.*

The firmware debounces the buttons for 25 ms. In scanning mode, it gives the servo 400 ms to settle on the first angle and 80 ms per step or after resume. It then triggers the HC-SR04 and waits up to 26 ms for an echo pulse. An echo time in microseconds divided by 58 gives the approximate distance in centimetres.

For each angle, the Arduino sends one reading over USB serial at **115200 baud**. The browser reads the stream using Web Serial and plots valid returns from **2–200 cm** on a 0–200 cm scale. Live measurements go directly from the attached board to the local browser.

Example serial output

```text
angle_deg,distance_cm,status
# STANDBY
# READY
# SCANNING
65,43.2,ok
70,,no_echo
75,245.0,out_of_range
# PAUSED
```

| Status | Meaning |
| --- | --- |
| `ok` | An echo produced a distance from 2 to 200 cm. The monitor plots the return. |
| `no_echo` | The echo wait timed out. The distance field is empty. |
| `out_of_range` | The sensor returned a distance outside the monitor's display window. The reading is reported without a plotted point. |
| Line beginning with `#` | A scanner state message. The possible states are `STANDBY`, `READY`, `SCANNING`, and `PAUSED`. |

## Flash the Arduino

1. Open the `Challenge3_UNO_R4_WiFi.ino` sketch in Arduino IDE 2.
2. Install **Arduino UNO R4 Boards** in **Boards Manager** and **Servo** by Arduino in **Library Manager**.
3. Connect the board with a USB data cable. Select **Arduino UNO R4 WiFi** and the port for your board.
4. Click **Verify**, then **Upload**. At startup, the firmware commands the servo to 90° and waits in **Standby**.
5. Close Arduino IDE's **Serial Monitor** and **Serial Plotter** before using the web page. The browser needs access to the same port.

The board target is `arduino:renesas_uno:unor4wifi`. The firmware has been compiled with Arduino UNO R4 Boards 1.6.0 and Servo 1.3.0. [Arduino IDE upload guide](https://support.arduino.cc/hc/en-us/articles/4733418441116-Upload-a-sketch-in-Arduino-IDE)

## Run live detection

1. In desktop Chrome or Edge, open the [Sonar Monitor](https://challenge3-sonar-viewer.splendidsun.chatgpt.site/).
2. Select **Connect Arduino** and choose the board's serial port. Use the HTTPS site or a local `localhost` preview for Web Serial. [Chrome Web Serial documentation](https://developer.chrome.com/docs/capabilities/serial)
3. Press **POWER** on the scanner to enter **Ready**, then press **SCAN**. The green LED turns on and the servo sweeps from 10° to 170° and back in 5° steps.
4. Put a broad, flat target about 30–50 cm in front of the sensor. When the sensor points at the target, check for **Valid echo**, a plausible distance, and a point on the polar display.
5. Press **SCAN** to pause or resume. Press **POWER** to return to standby and command the servo back to 90°. The POWER button controls software standby. The electronics stay powered.

The monitor shows the commanded servo angle as an estimate of the sensor's direction. Use **Mirror left and right** if the display moves opposite to your physical setup.

**Demo mode** generates example returns in the browser. It lets you test the display without connecting an Arduino.

## Evaluation plan

Use the checks below to evaluate the physical scanner. The ±10 cm criterion comes from the design sheet in Figure 1. The sweep check uses the angle limits in the current firmware.

| Check | Method | Expected result |
| --- | --- | --- |
| Distance accuracy | Place a flat target at 50, 100, and 150 cm. Record several `ok` readings while the sensor faces the target and compare them with the tape-measure distance. | Readings within ±10 cm of the known distance. |
| Sweep and clearance | Run a full sweep in both directions with the intended mount and cable routing. Watch the sensor and check the reported angles. | Angles step from 10° to 170° and back in 5° increments. The sensor and cables clear the housing. |
| Controls and LED | From standby, press **POWER**, then **SCAN**. Pause, resume, and return to standby. | The LED lights during scanning, readings stop on pause, and the servo returns to its 90° command in standby. |
| Live display | Move the target to a different distance and direction, then observe the next sweep. | A recent echo appears near the expected direction and changes distance as the target moves. |

The sketch has been compiled for UNO R4 WiFi. The viewer has been checked in demo mode and with simulated serial input. Record the results of the physical checks on the assembled scanner.

## Troubleshooting

| Symptom | Check |
| --- | --- |
| **Connect Arduino** is unavailable | Open the HTTPS page in desktop Chrome or Edge. Check that browser or device policies allow Web Serial. |
| No port appears | Try a USB data cable, reconnect the board, and verify that Arduino IDE lists a port. |
| The port is present but fails to open | Close Serial Monitor, Serial Plotter, and other tabs or apps using the board. Then reconnect from the page. |
| Connected and waiting for data | From startup or **Standby**, press **POWER**, then **SCAN**. From **Ready** or **Paused**, press **SCAN**. While the servo is sweeping, check the incoming lines counter under **Connection diagnostics**. If necessary, disconnect the page and test the same port in Serial Monitor at 115200 baud. |
| Repeated **No echo** | Check HC-SR04 5 V and GND. Verify TRIG is on D9 and ECHO is on D10. Face the sensor squarely at a flat target 30–50 cm away and clear any obstruction in front of the transducers. |
| **Outside display range** | Move the target into the 2–200 cm window to see it on the plot. |
| Servo jitters or the board resets | Check servo power and ground. If needed, use a separate regulated 5 V servo supply with a common ground. Check that the cables and enclosure allow the full sweep. |

## Publish on GitHub Pages

1. Create a GitHub repository, for example `challenge3-sonar`. A public repository can use Pages on GitHub Free.
2. Commit and push the project folder's contents. To upload through GitHub's web interface, use **Add file → Upload files** and keep `README.md`, `assets/`, `docs/`, and `firmware/` at the repository root. [GitHub file upload guide](https://docs.github.com/en/repositories/working-with-files/managing-files/adding-a-file-to-a-repository)
3. Open **Settings → Pages** and select **Deploy from a branch** as the source. Choose your branch, typically `main`, select **/docs**, and save.
4. When deployment completes, open the URL shown under **Settings → Pages**. It will usually look like `https://YOUR-USERNAME.github.io/challenge3-sonar/`. Open **Demo mode** to verify the hosted display before testing live USB input. [GitHub Pages publishing guide](https://docs.github.com/en/pages/getting-started-with-github-pages/configuring-a-publishing-source-for-your-github-pages-site)

To preview the page locally, run the following from the repository root with Python 3 installed.

```sh
python -m http.server 8000 --bind 127.0.0.1 --directory docs
```

Open [http://localhost:8000/](http://localhost:8000/) in your browser.
