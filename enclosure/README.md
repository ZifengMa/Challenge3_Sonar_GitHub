# V3 enclosure printing and assembly

The six printed parts house a bare Arduino UNO R4 WiFi, an SG90 servo and an HC-SR04 ultrasonic sensor. The assembled enclosure measures **120 × 100 × 94.8 mm** before adding feet. The servo turns the sensor horizontally at a fixed tilt.

## Choose the print files

The [combined STL](00_Challenge3_Enclosure_All_Parts.stl) places all six parts on one plate. Its footprint is about **226 × 211 mm**. Use a bed with at least **235 × 220 mm of usable area** to leave room for a skirt or brim. For a smaller bed, separate colours or an early fit check, use the individual STLs below. The largest individual footprint is **120 × 100 mm**.

| STL | Print orientation and checks |
| --- | --- |
| [01 Base](01_Base.stl) | Bottom down. Check the front holes, connector openings and long side vents for bridging or local support. |
| [02 Lid](02_Lid.stl) | Exterior face down. Check the four screw-head recesses in the slicer. |
| [03 Sensor head](03_Sensor_Head.stl) | Mounting plate down. Use local support at the tops of the two circular openings if needed. |
| [04 Sensor back](04_Sensor_Back.stl) | Rear exterior face down with the opening upwards. |
| [05 Waist trim](05_Waist_Trim.stl) | Flat. Print this 2 mm ring separately for the contrasting colour. |
| [06 Servo pedestal](06_Servo_Pedestal.stl) | Roof down with the opening upwards. Check the hub opening and screw bosses. |

The STLs are oriented for printing in millimetres. A starting profile for PLA or PETG is a 0.4 mm nozzle, 0.2 mm layers, three walls, four top and bottom layers, and 20% infill.

## Hardware

| Mount | Fasteners and fittings |
| --- | --- |
| UNO and lid | Four M3 × 6–8 mm plastic self-tapping screws for the board. Four M3 × 12 mm plastic self-tapping screws for the lid, with heads up to Ø6.5 mm. |
| Servo and pedestal | Two M2 × 10 mm screws with washers and nuts for the servo. Two M2 × 8 mm plastic self-tapping screws for the pedestal. Use the stock straight horn and centre screw. Thin cable ties or suitable M2 screws attach the horn to the sensor seat. |
| Sensor back | Two M2 × 10 mm plastic self-tapping screws and two soft foam pads about 3 × 10 × 2 mm. |
| Front panel and feet | Two 12 mm threaded normally open momentary buttons, one 5 mm green LED, and four optional Ø10 mm adhesive feet. The panel holes are Ø12.2, Ø5.2 and Ø12.2 mm. |

## Assemble and check the sweep

1. Fit the POWER button, green LED and SCAN button from left to right. Mount the bare UNO with USB-C and barrel jack facing the left-hand side openings. The USB-C opening is 18 × 11.6 mm. Test it with your cable and check that the panel terminals and board connectors will fit below the lid.
2. Bolt the SG90 to the lid and screw the pedestal on from underneath. Power the servo to centre it at 90°, then disconnect power. Install the straight horn so its hub enters the Ø18 mm opening and its wings clear the roof. Fasten the sensor seat facing forwards.
3. Insert the HC-SR04 from behind with the four pins down and both metal transducer faces exposed. The openings are Ø17.8 mm at 26 mm centres. Connect the leads, route them through the lower rear slot, and fit the back with foam pads lightly bearing on the PCB edges.
4. Route the probe leads through the lid and leave a loose loop on the moving side. Test at small angles around the centre and gradually extend to the firmware’s 10°–170° sweep. Watch for fouling at the horn, cable tension at both ends and connectors rubbing the lid. Fit the trim and lid once the cable runs clear.

Measure the actual servo ears, transducer spacing, button threads and cable plugs before printing the full set. The enclosure is sized for the bare board and panel hardware. The full-size bench breadboard and its tactile buttons require separate mounting. The STL meshes and nominal CAD clearances were checked. Physical print fit and cable clearance still need a trial assembly.

[Assembled enclosure](../assets/enclosure-assembly.png) · [Exploded view](../assets/enclosure-exploded.png)
