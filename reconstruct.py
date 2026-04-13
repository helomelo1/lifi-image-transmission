import serial
import numpy as np
import matplotlib.pyplot as plt

# ── CONFIG ──────────────────────────────────────────
PORT = "/dev/cu.usbmodem101"   # Mac: /dev/cu.usbmodem...
                                # Windows: COM3, COM4 etc.
BAUD = 115200
# ────────────────────────────────────────────────────

ser = serial.Serial(PORT, BAUD, timeout=120)
print(f"Listening on {PORT} at {BAUD} baud...\n")

plt.ion()
fig, axes = plt.subplots(1, 2, figsize=(10, 5))
axes[0].set_title("Transmitted (reference)")
axes[1].set_title("Received")
for ax in axes:
    ax.axis("off")
plt.tight_layout()
plt.show()

frame_count = 0

while True:
    line = ser.readline().decode("utf-8", errors="ignore").strip()

    if line == "IMAGE_START":
        size = int(ser.readline().decode("utf-8", errors="ignore").strip())
        print(f"Receiving {size}x{size} image...")

        rows = []
        for _ in range(size):
            row_line = ser.readline().decode("utf-8", errors="ignore").strip()
            vals = [int(v) for v in row_line.split()]
            rows.append(vals)

        end = ser.readline().decode("utf-8", errors="ignore").strip()

        if end == "IMAGE_END" and len(rows) == size:
            frame_count += 1
            arr = np.array(rows, dtype=np.uint8)

            # Save txt and png
            np.savetxt("received_image.txt", arr, fmt="%d")
            plt.imsave("received_image.png", arr, cmap="gray")
            print(f"Frame {frame_count} saved — received_image.txt + received_image.png")

            # Update display
            axes[1].imshow(arr, cmap="gray", vmin=0, vmax=255)
            axes[1].set_title(f"Received — frame {frame_count} ({size}x{size})")
            fig.canvas.draw()
            fig.canvas.flush_events()

        else:
            print("Frame corrupted — waiting for next frame.")