# Wokwi 74LS74 Custom Chip

Custom chip for [Wokwi](https://wokwi.com/) modeling the [74LS74 IC](https://www.ti.com/lit/ds/symlink/sn74ls74a.pdf).

The actual source code for the chip lives in [src/main.cpp](src/main.cpp), and the pins are described in [chip.json](chip.json).

## Building

The easiest way to build the project is to open it inside a Visual Studio Code dev container, and then run the `make` command.

## Testing

You can test this project using the [Wokwi extension for VS Code](https://marketplace.visualstudio.com/items?itemName=wokwi.wokwi-vscode). Open the project with Visual Studio Code, press "F1" and select "Wokwi: Start Simulator".

Open another temimal window with a shell prompt to copy the test code to the device.
```bash
mpremote wokwi fs cp test/main.py :main.py
```

Then switch back to the Wokwi Terminal and press `Ctrl-D` to start running the test code.

## License

This project is licensed under the MIT license. See the [LICENSE](LICENSE) file for more details.
