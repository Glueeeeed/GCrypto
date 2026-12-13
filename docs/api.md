# GCrypto API

Import the module in a Glue file with `import crypto;`. The following functions make up the convenience API declared in `crypto.glue`.

## `randomBytes`

```c
func int? randomBytes(Ptr<byte> output, int length)
```

Writes `length` random bytes to the `output` buffer. The function does not allocate the buffer. Pass the address of an array element in an array with at least `length` elements.

The result is a nullable `int`: 

The value `1` indicates success, while `nulo` indicates an error.

```c
import core;
import crypto;

func int main() {
    byte[16] data = {0};
    int? result = randomBytes(&data[0], 16);

    if (isNulo(result)) {
        shout(getReason(result));
        return 1;
    }

    shout("Generated 16 bytes.");
    return 0;
}
```

The buffer is owned and managed by the caller. Do not pass a pointer to an array smaller than the requested length.

## `toBase64`

```c
func string toBase64(Ptr<byte> bytes, int length)
```

Returns a newly allocated string. The length must be positive. 


Release the returned string exactly once with `wipeBase64`. Do not release it with another function or use it after it has been released.

## `toBytes`

```c
func Ptr<byte> toBytes(string value, Ptr<int> length)
```

Decodes a Base64 string and returns a pointer to an allocated byte buffer. `length` must point to an `int` variable; on success, the function writes the number of decoded bytes to it. 

Invalid Base64 text, or text shorter than 4 characters, causes the program to terminate through `abortar`. If the C conversion fails, the wrapper also calls `abortar` with the message `Failed to convert base64 to bytes`. 

## `wipeBase64`

```c
func wipeBase64(string value)
```

Zeroes the contents of the supplied null-terminated string and then releases its memory. Use this function for a string returned by `toBase64` after you are done using it. Do not call it more than once for the same string.

## `wipeBytes`

```c
func wipeBytes(Ptr<byte> value)
```

Releases the buffer returned by `toBytes`. The implementation calls `free` and **does not overwrite the bytes before releasing the memory**. Call this function exactly once when the buffer is no longer needed; do not read the pointer after it has been released.

## Example encoding and decoding

```c
import crypto;

func int main() {
    byte[3] original = {7, 0, 42};
    string encoded = toBase64(&original[0], 3);

    int decodedLength = -1;
    Ptr<byte> decoded = toBytes(encoded, &decodedLength);

    if (decodedLength != 3) {
        wipeBytes(decoded);
        wipeBase64(encoded);
        return 1;
    }

    // This is a binary buffer; its second byte may have a value of zero.
    byte firstByte = *decoded;

    wipeBytes(decoded);
    wipeBase64(encoded);
    return 0;
}
```

In this example, `toBytes` sets `decodedLength`, and `decoded` and `encoded` are separate allocations. Release each with its corresponding function. The `firstByte` variable demonstrates reading through a pointer; do not access it if the buffer is empty.

## Usage Notes

- Buffers passed as `Ptr<byte>` must be valid and have the required length. Glue pointers do not store buffer-size information.
- `randomBytes` fills memory owned by the caller, while `toBase64` and `toBytes` return allocated results.
- Do not use or release memory again after calling `wipeBase64` or `wipeBytes`.
- When compiling natively, link libsodium, for example with `--link-arg -lsodium`.