# Lockit - A CLI message/file encryptor

## Installation

```bash
git clone git@github.com:ihawar/lockit-cpp.git --recursive

cd lockit-cpp

cmake -B build

cmake --build build
```

Then you will have access to the executable at `build/locket`. And you can add it to path if you want.

## Usage

```bash
Usage:
  Encrypt message: lockit -p PASSWORD -m MESSAGE
  Encrypt file:    lockit -p PASSWORD -f INPUT -o OUTPUT
  Decrypt:         lockit -p PASSWORD -m ENCRYPTED -d
  Decrypt file:    lockit -p PASSWORD -f INPUT -o OUTPUT -d

```
