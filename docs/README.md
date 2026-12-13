# GCrypto Documentation

GCrypto provides functions for the Glue programming language to generate random bytes and convert between binary data and Base64. The library uses [libsodium](https://libsodium.org/) for random number generation and Base64 handling.

## Requirements and Compilation

Install libsodium along with its development files. The package is called `libsodium-dev` on Debian and Ubuntu, for example, and `libsodium-devel` on Fedora.

Place `crypto.glue` and `crypto.c` in the Glue library directory (`libs`), then import the module in your program:

```glue
import crypto;
```

Compile the program natively and pass `-lsodium` to the linker:

```sh
glue src/main.glue --output app --link-arg -lsodium
./app
```


## Documentation

- [Functions and Usage Examples](api.md) descriptions of `randomBytes`, `toBase64`, `toBytes`, `wipeBase64`, and `wipeBytes`, memory management, and examples.
