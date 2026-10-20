# bundlex

Packs and unpacks `.bnd` bundles, the format our build farm uses to ship
plug-in assets between hosts. A bundle is one file holding several named
members; `bundlex extract` writes them under a destination directory.

```
$ ./bundlex pack assets.bnd logo.png strings/en.json
OK packed 2 members into assets.bnd
$ ./bundlex list assets.bnd
OK logo.png 8124
OK strings/en.json 312
$ ./bundlex extract assets.bnd /srv/plugins/acme
OK extracted 2 members into /srv/plugins/acme
```

## The format

All integers are little-endian.

```
header: magic "BNDL" (4 bytes), version u16 (= 1), member count u16
member: name length u16, data length u32, name bytes, data bytes
```

Member names are relative paths of up to 255 bytes. On extraction the
destination directory is created if needed, as are the directories of nested
members. A member may not escape the destination: absolute paths and paths
that start with `..` are refused.

## Building

`make` builds `./bundlex`; `make test` runs the tests. `make fuzz CC=clang`
builds a libFuzzer harness for the archive reader.
