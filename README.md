# Arduino Light Transmittance Meter

An Arduino Uno based device that measures **how much light passes through a liquid** and shows the result as a percentage on a 16x2 LCD. It can be used to compare the clarity (turbidity) of liquids such as clean water, cloudy water or tea.

Developed as a Microprocessors course project. The circuit was first designed and simulated in **Proteus**, then built on a breadboard and tested with real samples.

> 🇹🇷 **Türkçe özet:** Arduino Uno ile yapılmış bir ışık geçirgenliği ölçer. Bir LED'in ışığı sıvı numunesinden geçip LDR'ye ulaşıyor; cihaz önce referans (temiz) numuneyi ölçüyor, ardından test numunesinin geçirgenliğini referansa göre yüzde olarak LCD ekranda gösteriyor. Devre önce Proteus'ta tasarlanıp simüle edildi, sonra breadboard üzerinde kurulup gerçek numunelerle test edildi.

![Setup overview](docs/images/setup_overview.jpeg)

## How it works

1. An LED inside a closed, light-proof box shines through the sample (a bottle placed in an opening on top of the box).
2. An LDR (light dependent resistor) on the other side of the sample, in a voltage divider with a 10 kΩ resistor, converts the received light into a voltage read on analog pin **A0**.
3. Each measurement is the **average of 16 ADC readings** to reduce noise.
4. **Button 1** stores a *reference* reading (e.g. a bottle of clean water).
5. **Button 2** measures the current sample and calculates

   ```
   transmittance (%) = sample / reference × 100
   ```

   The result is shown on the LCD. If no reference has been taken yet, an error message is shown.

## Results

| Sample | Reading on LCD |
|---|---|
| Reference (clean water bottle) | raw value `311` |
| Clean water | **84 %** |
| Cloudy water | **44 %** |
| Dark brown liquid | **10 %** |

| Reference | Clean water | Cloudy water |
|---|---|---|
| ![Reference](docs/images/reference_measurement.jpeg) | ![Clean water](docs/images/clean_water_84.jpeg) | ![Cloudy water](docs/images/cloudy_water_44.jpeg) |

🎥 A short demo video is in [`docs/video/demo.mp4`](docs/video/demo.mp4).

## Hardware

| Component | Qty | Notes |
|---|---|---|
| Arduino Uno | 1 | ATmega328P |
| 16x2 character LCD (HD44780) | 1 | 4-bit mode |
| 10 kΩ potentiometer | 1 | LCD contrast |
| LDR (photoresistor) | 1 | with 10 kΩ resistor as voltage divider |
| LED | 1 | light source, 330 Ω series resistor |
| Push button | 2 | use internal pull-ups |
| Cardboard box | 1 | blocks ambient light |

### Pin connections

| Arduino pin | Connected to |
|---|---|
| D12 | LCD RS |
| D11 | LCD E |
| D7, D6, D5, D4 | LCD D4, D5, D6, D7 |
| D8 | Button 1 – reference |
| D9 | Button 2 – measure |
| D2 | LED (through 330 Ω) |
| A0 | LDR / 10 kΩ divider output |

### Circuit schematic (Proteus)

![Circuit schematic](docs/images/circuit_schematic.png)

The Proteus project file is in [`simulation/light_meter_proteus.pdsprj`](simulation/light_meter_proteus.pdsprj).

## Getting started

1. Open [`firmware/light_meter/light_meter.ino`](firmware/light_meter/light_meter.ino) in the Arduino IDE (the `LiquidCrystal` library is built in).
2. Select **Board: Arduino Uno** and the correct port, then upload.
3. Place the reference sample in the box and press **Button 1**.
4. Replace it with the sample to test and press **Button 2**.

## Repository structure

```
├── firmware/light_meter/light_meter.ino   # Arduino source code
├── simulation/light_meter_proteus.pdsprj  # Proteus design & simulation
└── docs/
    ├── images/                            # schematic and photos
    └── video/demo.mp4                     # demo video
```

## Possible improvements

- Use a calibrated photodiode / light sensor (e.g. BH1750) instead of an LDR for more linear readings
- Show results over serial and log them to a computer
- Compensate for ambient light by also taking a reading with the LED off
- Design a 3D-printed sample holder and a PCB instead of breadboard wiring

## License

[MIT](LICENSE)
