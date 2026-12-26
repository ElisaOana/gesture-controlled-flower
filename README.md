# Gesture-Controlled Robotic Flower

A robotic flower that opens when a hand moves within 20 cm of an ultrasonic sensor. A servo moves the petals gradually over about three seconds. The flower closes when the hand moves away or the sensor receives no echo.

![A hand triggers the flower to open and close](./flower.gif)

## Hardware

| Component | Arduino Uno pin |
| --- | --- |
| Ultrasonic sensor trigger | D2 |
| Ultrasonic sensor echo | D3 |
| Servo signal | D9 |

Use a supply rated for the servo and connect its ground to the Arduino ground.

## Run

1. Install the **Servo** library from Arduino IDE Library Manager.
2. Open **robotic_flower/robotic_flower.ino** and select the board and port.
3. Check the servo travel with the linkage disconnected. Adjust **pozInchisa** (closed, 160°) and **pozDeschisa** (open, 40°) to fit your mechanism before attaching the petals.
4. Upload the sketch and test with your hand at 10 cm and 30 cm.

The sketch checks distance again after each movement finishes. The sensor timeout is 30 ms.

