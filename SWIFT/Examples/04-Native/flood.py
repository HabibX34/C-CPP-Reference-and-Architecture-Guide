"""Exercise both pipes beyond typical kernel pipe capacity without a shell."""
import os
for _ in range(128):
    os.write(1, b'O' * 4096)
    os.write(2, b'E' * 4096)
