from machine import Pin
from utime import sleep

class FlipFlop:
    def __init__(self, clr: int | Pin, d: int | Pin, clk: int | Pin, pr: int | Pin, q: int | Pin, nq: int | Pin) -> None:
        self._clr = Pin(clr, Pin.OUT, value=True)
        self._d = Pin(d, Pin.OUT, value=False)
        self._clk = Pin(clk, Pin.OUT, value=False)
        self._pr = Pin(pr, Pin.OUT, value=True)
        self._q = Pin(q, Pin.IN)
        self._nq = Pin(nq, Pin.IN)

    def clr(self) -> None:
        self._clr.off()
        sleep(0.001)
        self._clk.on()

    def pr(self) -> None:
        self._pr.off()
        sleep(0.001)
        self._pr.on()

    def set(self, value: bool) -> None:
        self._d.value(value)
        self._clk.on()
        sleep(0.001)
        self._clk.off()

    def q(self) -> bool:
        return self._q.value() != 0

    def nq(self) -> bool:
        return self._nq.value() != 0

FF0 = FlipFlop(15, 14, 13, 12, 11, 10)
FF1 = FlipFlop(21, 20, 19, 18, 17, 16)

def main(delay: int = 250) -> None:
    try:
        FF0.set(FF0.nq())
        print(f"1: {FF0.q()}")
        sleep(delay / 1000.0)
        while True:
            FF1.set(FF0.nq())
            print(f"2: {FF1.q()}")
            sleep(delay / 1000.0)
            FF0.set(FF1.q())
            print(f"1: {FF0.q()}")
            sleep(delay / 1000.0)
            
    except KeyboardInterrupt:
        pass

if __name__ == '__main__':
    # Wait for USB to be ready
    sleep(0.1)
    main()
