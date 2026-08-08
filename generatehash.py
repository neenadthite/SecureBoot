import struct
import hashlib

IMAGE_MAGIC = 0x53424F54
HEADER_SIZE = 256

MAGIC_OFFSET          = 0x00
HEADER_SIZE_OFFSET    = 0x04
HEADER_VERSION_OFFSET = 0x08
IMAGE_VERSION_OFFSET  = 0x0C
IMAGE_SIZE_OFFSET     = 0x10
SHA256_OFFSET         = 0x14

with open("004_SecureBoot_Application.bin", "rb") as f:
    image = bytearray(f.read())

payload = image[HEADER_SIZE:]
image_size = len(payload)
struct.pack_into("<I", image, HEADER_SIZE_OFFSET, HEADER_SIZE)
struct.pack_into("<I", image, HEADER_VERSION_OFFSET, 1)
struct.pack_into("<I", image, IMAGE_VERSION_OFFSET, 1)
struct.pack_into("<I", image, IMAGE_SIZE_OFFSET, image_size)
digest = hashlib.sha256(payload).digest()
image[SHA256_OFFSET:SHA256_OFFSET + 32] = digest

print("Total image size:", len(image))

print("First 16 bytes:")
print(image[:16].hex())

print("Bytes at 0x100:")
print(image[0x100:0x110].hex())

print("Bytes at 0x200:")
print(image[0x200:0x210].hex())

with open("Signed_Image.bin", "wb") as f:
    f.write(image)

print("Payload Size :", image_size)
print("SHA256       :", digest.hex())