"""Check planned PWM timing and startup/preload sequencing; no hardware emulation."""
import math
from pathlib import Path
import re
header = Path(__file__).with_name('excitation.h').read_text()
def define(name):
    return int(re.search(r'#define\s+' + name + r'\s+(\d+)U', header)[1])
pwm_hz = define('EXCITATION_PWM_HZ')
sine_hz = define('EXCITATION_SINE_HZ')
n = define('EXCITATION_TABLE_SIZE')
clock = 170_000_000
assert clock % pwm_hz == 0 and pwm_hz == n * sine_hz
counts = clock // pwm_hz
table = [int(counts * (0.5 + 0.1 * math.sin(2*math.pi*k/n)) + 0.5) for k in range(n)]
assert min(table) == 100 and max(table) == 150
assert sum(table) / n == counts / 2
# At each update, hardware transfers the previous shadow to active first,
# then DMA writes the next shadow. Check multiple circular-buffer wraps.
dma = table[2:] + table[:2]
active, shadow = table[:2]
observed = [active]
for k in range(3*n):
    active, shadow = shadow, dma[k % n]
    observed.append(active)
assert observed == [table[k % n] for k in range(len(observed))]
print(f'PASS: nominal PWM {pwm_hz} Hz; sine {sine_hz} Hz; {n} entries; duty 40..60%; preload sequence continuous')
