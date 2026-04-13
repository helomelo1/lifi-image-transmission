from skimage import data
from PIL import Image
import numpy as np
import os

# ── CONFIG ──────────────────────────────────────────
IMG_SIZE    = 64       # must match IMG_SIZE in transmitter.cpp
SKETCH_DIR  = "/Users/shrihari/Documents/Arduino/sketch_apr13a"
# ────────────────────────────────────────────────────

img = Image.fromarray(data.camera())
img = img.resize((IMG_SIZE, IMG_SIZE))
img = img.convert("L")
pixels = np.array(img)

output_path = os.path.join(SKETCH_DIR, "image_data.h")

with open(output_path, "w") as f:
    f.write(f"uint8_t image[{IMG_SIZE}][{IMG_SIZE}] = {{\n")
    for row in range(IMG_SIZE):
        vals = ", ".join(str(pixels[row][col]) for col in range(IMG_SIZE))
        comma = "," if row < IMG_SIZE - 1 else ""
        f.write(f"  {{{vals}}}{comma}\n")
    f.write("};\n")

print(f"Saved image_data.h to {output_path}")

import matplotlib.pyplot as plt
plt.imshow(img, cmap="gray", vmin=0, vmax=255)
plt.title(f"Image being transmitted ({IMG_SIZE}x{IMG_SIZE})")
plt.axis("off")
plt.show()