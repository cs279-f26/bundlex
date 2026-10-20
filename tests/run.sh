#!/bin/sh
# Usage: tests/run.sh ./bundlex
set -u
bin=$(cd "$(dirname "${1:-./bundlex}")" && pwd)/$(basename "${1:-./bundlex}")
fail=0
work=$(mktemp -d)
cd "$work"
mkdir -p in/strings out
echo logo > in/logo.png
echo '{"a":1}' > in/strings/en.json
ok() { if [ "$1" = 0 ]; then echo "PASS $2"; else echo "FAIL $2: $3"; fail=1; fi; }
has() { case $2 in *"$3"*) echo "PASS $1" ;; *) echo "FAIL $1: expected '$3' in: $2"; fail=1 ;; esac; }
cd in
out=$("$bin" pack ../a.bnd logo.png strings/en.json 2>&1); has pack "$out" 'OK packed 2 members'
cd "$work"
out=$("$bin" list a.bnd 2>&1);               has list "$out" 'OK strings/en.json'
out=$("$bin" extract a.bnd out 2>&1);        has extract "$out" 'OK extracted 2 members'
[ -f out/logo.png ] && ok 0 extracted-file || ok 1 extracted-file "out/logo.png missing"
[ -f out/strings/en.json ] && ok 0 nested-dir || ok 1 nested-dir "out/strings/en.json missing"
out=$("$bin" list missing.bnd 2>&1);         has nofile "$out" 'is not a bundle'
printf 'NOPE\001\000\000\000' > bad.bnd
out=$("$bin" list bad.bnd 2>&1);             has badmagic "$out" 'is not a bundle'
printf 'BNDL\001\000\001\000\377\377\001\000\000\000x' > trunc.bnd
out=$("$bin" list trunc.bnd 2>&1);           has damaged "$out" 'damaged'
printf 'BNDL\001\000\001\000\013\000\001\000\000\000/etc/passwdX' > abs.bnd
out=$("$bin" extract abs.bnd out 2>&1);      has absolute "$out" 'refusing member name'
printf 'BNDL\001\000\001\000\016\000\001\000\000\000../escaped.txtX' > up.bnd
out=$("$bin" extract up.bnd out 2>&1);       has leading-dotdot "$out" 'refusing member name'
printf 'BNDL\001\000\000\000' > empty.bnd
out=$("$bin" list empty.bnd 2>&1);           has empty "$out" 'OK empty'
cd / && rm -rf "$work"
exit $fail
