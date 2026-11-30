# Wokwi Template Chip Example

This is a custom chip template for [Wokwi](https://wokwi.com/).

## Pin names

| Name | Description    |
| ---- | -------------- |
| CLR1 | Clear FF1      |
| D1   | Data In FF1    |
| CLK1 | Clock FF1      |
| PR1  | Preset FF1     |
| Q1   | Output FF1     |
| NQ1  | Complement FF1 |
| GND  | Ground         |
| NQ2  | Complement FF2 |
| Q2   | Output FF2     |
| PR2  | Preset FF2     |
| CLK2 | Clock FF2      |
| D2   | Data In FF2    |
| CLR2 | Clear FF2      |
| VCC  | Supply voltage |

## Usage

To use this chip in your project, include it as a dependency in your `diagram.json` file:

```json
  "dependencies": {
    "chip-74ls74": "github:twsimpson/chip-74ls74-wokwi@1.0.0"
  }
```

Then, add the chip to your circuit by adding a `chip-74ls74` item to the `parts` section of diagram.json:

```json
  "parts": {
    ...,
    { "type": "chip-74ls74", "id": "chip1" }
  },
```

For a complete example, see [the inverter chip test project](https://wokwi.com/projects/350946636543820370).
