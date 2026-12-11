# Mini-Challenge 3 · Ultrasonic Scanning Radar

An Arduino UNO R4 WiFi turns an HC-SR04 ultrasonic sensor with an SG90 servo. At each scan angle, it times the returning echo to estimate distance and sends the angle, distance, and echo status over USB. The English-language Sonar Monitor plots recent echoes on a polar display and shows the live reading, scanner state, and connection diagnostics.

Select **Demo mode** to try the 0–100 cm radar display without hardware. For live measurements, connect the Arduino by USB to the computer running the browser. [Open the live Sonar Monitor](https://challenge3-sonar-viewer.splendidsun.chatgpt.site/)

## Team

- Aziz Alshammari
- Omar Boareki
- Turki Fayrouz
- Zifeng Ma

## Repository contents

| File | Purpose |
| --- | --- |
| [`docs/index.html`](docs/index.html) | Complete Sonar Monitor with a 0–100 cm polar plot, Web Serial, selectable distance correction, and a browser demo. |
| [`firmware/Challenge3_UNO_R4_WiFi/Challenge3_UNO_R4_WiFi.ino`](firmware/Challenge3_UNO_R4_WiFi/Challenge3_UNO_R4_WiFi.ino) | Arduino sketch for the physical scanner. Keep the sketch in its identically named folder. |
| [`enclosure/`](enclosure/) | V3 printing and assembly guide, six individual STL parts, and a complete print plate. |
| [`assets/`](assets/) | Design and wiring diagrams, breadboard prototype photo, firmware flow, and enclosure previews. |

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

## V3 enclosure and 3D printing

![Assembled V3 sonar enclosure with its rotating sensor head, blue trim, two buttons, and green LED](assets/enclosure-assembly.png)

*Figure 4. CAD view of the assembled case and controls.*

The enclosure is **120 × 100 × 94.8 mm** before adding rubber feet. The base holds a bare UNO R4 WiFi. The removable lid supports the SG90, and the rotating two-piece head protects the HC-SR04 board while exposing both transducers. The front panel takes two **12 mm threaded, normally open momentary buttons** and one **5 mm LED**.

- The [combined STL](enclosure/00_Challenge3_Enclosure_All_Parts.stl) places all six parts on one **226 × 211 mm** footprint. Allow at least about **235 × 220 mm** of usable print area for this layout.
- For a smaller bed, separate colours, or individual fit checks, use the six STL files listed in the [printing and assembly guide](enclosure/README.md). The guide includes hardware sizes, print orientations, and assembly order.
- Refer to the [exploded CAD view](assets/enclosure-exploded.png) when fitting the blue trim, lid, servo pedestal, and sensor cover.

## Firmware flow and serial output

![Firmware flowchart showing button debouncing, scan-state checks, echo timing, distance classification, and the repeat loop](assets/firmware-flow.jpg)

*Figure 5. Arduino firmware flow from standby through scanning, echo measurement, and USB reporting.*

The firmware debounces the buttons for 25 ms. In scanning mode, it gives the servo 400 ms to settle on the first angle and 80 ms per step or after resume. It then triggers the HC-SR04 and waits up to 26 ms for an echo pulse. An echo time in microseconds divided by 58 gives the approximate distance in centimetres.

For each angle, the Arduino sends a raw distance and status over USB serial at **115200 baud**. The firmware labels raw distances from **2–200 cm** as `ok`. The browser applies its own display range after the selected distance correction.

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
| `ok` | The firmware received an echo with a raw distance from 2 to 200 cm. |
| `no_echo` | The echo wait timed out. The distance field is empty. |
| `out_of_range` | The firmware received an echo with a raw distance outside 2–200 cm and still sent the numeric value. |
| Line beginning with `#` | A scanner state message. The possible states are `STANDBY`, `READY`, `SCANNING`, and `PAUSED`. |

### Radar scale and distance correction

The radar starts at **0 cm** in the centre and ends at **100 cm** on the outer ring. It draws rings at **10, 25, 50, 75, and 100 cm**. The readout and point position use the same distance. By default, this is the original centimetre value from the Arduino.

| Setting | Effect on USB readings | Example from raw serial |
| --- | --- | --- |
| **Standard (×1)** | Default. Uses the raw distance in centimetres. | A raw `100.0` appears as **100.0 cm**, on the outer ring. |
| **Calibrated (×0.1)** | Optional prototype multiplier. | A raw `100.0` appears as **10.0 cm**. |
| **Calibrated (×0.2)** | Optional prototype multiplier. | A raw `100.0` appears as **20.0 cm**. |

A numeric result outside the display window appears in telemetry with **Outside display range**. **Connection diagnostics → Latest serial line** shows the Arduino's original line. Use **Standard (×1)** when comparing firmware readings with tape measurements. Use a prototype multiplier only after checking it against known distances.

## Flash the Arduino

1. Open the `Challenge3_UNO_R4_WiFi.ino` sketch in Arduino IDE 2.
2. Install **Arduino UNO R4 Boards** in **Boards Manager** and **Servo** by Arduino in **Library Manager**.
3. Connect the board with a USB data cable. Select **Arduino UNO R4 WiFi** and the port for your board.
4. Click **Verify**, then **Upload**. At startup, the firmware commands the servo to 90° and waits in **Standby**.
5. Close Arduino IDE's **Serial Monitor** and **Serial Plotter** before using the web page. The browser needs access to the same port.

The board target is `arduino:renesas_uno:unor4wifi`. The firmware has been compiled with Arduino UNO R4 Boards 1.6.0 and Servo 1.3.0. [Arduino IDE upload guide](https://support.arduino.cc/hc/en-us/articles/4733418441116-Upload-a-sketch-in-Arduino-IDE)

## Run live detection

1. Plug the Arduino into the computer with a USB data cable. Open the detector in desktop Chrome or Edge on that computer. [Sonar Monitor](https://challenge3-sonar-viewer.splendidsun.chatgpt.site/)
2. Select **Connect Arduino** and choose the board's serial port. Use the HTTPS site or a local `localhost` preview for Web Serial. [Chrome Web Serial documentation](https://developer.chrome.com/docs/capabilities/serial)
3. Press **POWER** on the scanner to enter **Ready**, then press **SCAN**. The green LED turns on and the servo sweeps from 10° to 170° and back in 5° steps.
4. Put a broad, flat target about 30–50 cm in front of the sensor. Start with **Standard (×1)** to compare the raw reading against the measured distance. Check near the centre of the sweep while the sensor faces the target, then select the correction that matches your measurements.
5. Press **SCAN** to pause or resume. Press **POWER** to return to standby and command the servo back to 90°. The POWER button controls software standby. The electronics stay powered.

The monitor shows the commanded servo angle as an estimate of the sensor's direction. Use **Mirror left and right** if the display moves opposite to your physical setup.

**Demo mode** generates two example targets in each visitor's browser. A visitor can use the demo without hardware. Live mode reads the board attached to the computer running that browser.

## Evaluation plan

Use the checks below to evaluate the physical scanner. The ±10 cm criterion comes from the design sheet in Figure 1. The sweep check uses the angle limits in the current firmware.

| Check | Method | Expected result |
| --- | --- | --- |
| Firmware distance accuracy | Use Arduino IDE's Serial Monitor at 115200 baud. Place a flat target at 50, 100, and 150 cm and record several raw `ok` readings while the sensor faces it. | Raw readings within ±10 cm of the known distance, as set out in the design sheet. |
| Sweep and clearance | Run a full sweep in both directions with the intended mount and cable routing. Watch the sensor and check the reported angles. | Angles step from 10° to 170° and back in 5° increments. The sensor and cables clear the housing. |
| Controls and LED | From standby, press **POWER**, then **SCAN**. Pause, resume, and return to standby. | The LED lights during scanning, readings stop on pause, and the servo returns to its 90° command in standby. |
| Live display and calibration | Compare readings at about 30 and 50 cm. Record the raw serial line, selected correction, displayed value, and point position at each distance. | The point follows the displayed distance and matches the expected direction. Compare the corrected readout against the tape measurement at both distances. |

The sketch has been compiled for UNO R4 WiFi. The viewer passed demo and simulated USB tests, including a raw **100.0 cm** reading plotted on the **100 cm** ring in Standard mode. The STL meshes passed watertightness and layout checks. Physical print fit and measured distance accuracy are bench checks for the assembled scanner.

## Troubleshooting

| Symptom | Check |
| --- | --- |
| **Connect Arduino** is unavailable | Open the HTTPS page in desktop Chrome or Edge. Check that browser or device policies allow Web Serial. |
| No port appears | Try a USB data cable, reconnect the board, and verify that Arduino IDE lists a port. |
| The port is present but fails to open | Close Serial Monitor, Serial Plotter, and other tabs or apps using the board. Then reconnect from the page. |
| Connected and waiting for data | From startup or **Standby**, press **POWER**, then **SCAN**. From **Ready** or **Paused**, press **SCAN**. While the servo is sweeping, check the incoming lines counter under **Connection diagnostics**. If necessary, disconnect the page and test the same port in Serial Monitor at 115200 baud. |
| Repeated **No echo** | Check HC-SR04 5 V and GND. Verify TRIG is on D9 and ECHO is on D10. Face the sensor squarely at a flat target 30–50 cm away and clear any obstruction in front of the transducers. |
| **Outside display range** | Check the selected multiplier and the raw serial line. The polar plot uses the **0–100 cm** display window. |
| Distance differs from a tape measurement | Use a flat target facing the sensor near the middle of the sweep, then compare the raw serial value and the displayed value at two known distances. |
| Servo jitters or the board resets | Check servo power and ground. If needed, use a separate regulated 5 V servo supply with a common ground. Check that the cables and enclosure allow the full sweep. |

## Publish on GitHub Pages

1. Create a GitHub repository, for example `challenge3-sonar`. A public repository can use Pages on GitHub Free.
2. Commit and push the project folder's contents. To upload through GitHub's web interface, use **Add file → Upload files** and preserve the folder structure shown under **Repository contents**. [GitHub file upload guide](https://docs.github.com/en/repositories/working-with-files/managing-files/adding-a-file-to-a-repository)
3. Open **Settings → Pages** and select **Deploy from a branch** as the source. Choose your branch, typically `main`, select **/docs**, and save.
4. When deployment completes, open the URL shown under **Settings → Pages**. It will usually look like `https://YOUR-USERNAME.github.io/challenge3-sonar/`. Open **Demo mode** to verify the hosted display before testing live USB input. [GitHub Pages publishing guide](https://docs.github.com/en/pages/getting-started-with-github-pages/configuring-a-publishing-source-for-your-github-pages-site)

To preview the page locally, run the following from the repository root with Python 3 installed.

```sh
python -m http.server 8000 --bind 127.0.0.1 --directory docs
```

Open [http://localhost:8000/](http://localhost:8000/) in your browser.
