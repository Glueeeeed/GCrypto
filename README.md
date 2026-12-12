### GCrypt - Cryptography Library for Glue programming language
Using GCrypt requires having the libsodium library installed on your system (including development headers/libraries, such as libsodium-devel on Fedora).


## Warning

When compiling a program with the glue compiler, you must pass the -lsodium flag to the linker via --link-arg, for example:

``` bash
./glue ../Examples/test.glue --link-arg -lsodium

```