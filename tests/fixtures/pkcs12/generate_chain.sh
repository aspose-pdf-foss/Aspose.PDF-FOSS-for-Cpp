#!/usr/bin/env bash
# Regenerates the certificate-chain fixtures (OpenSSL 3). Test material only:
# throwaway keys, password "test".
#
#   chain_root.pem      self-signed root CA
#   chain_leaf.p12      signer issued by an intermediate CA (the .p12 holds
#                       the intermediate, not the root)
#   chain_expired.p12   signer from the same intermediate, valid 2020-2021
#   chain_noca.p12      signer issued by a certificate without cA=TRUE
set -euo pipefail
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

cat > "$work/ca.cnf" <<'CNF'
[ ca ]
default_ca = local
[ local ]
dir = WORK
database = $dir/index.txt
new_certs_dir = $dir
serial = $dir/serial
default_md = sha256
policy = any
copy_extensions = none
[ any ]
commonName = supplied
[ v3_ca ]
basicConstraints = critical, CA:TRUE
keyUsage = critical, keyCertSign, cRLSign
[ v3_leaf ]
basicConstraints = CA:FALSE
keyUsage = critical, digitalSignature, nonRepudiation
CNF
sed -i "s|WORK|$work|" "$work/ca.cnf"
touch "$work/index.txt"
echo 1000 > "$work/serial"

issue() {  # issue <csr> <ca-cert> <ca-key> <ext> <out> [startdate enddate]
    local extra=()
    if [ $# -ge 7 ]; then extra=(-startdate "$6" -enddate "$7"); else extra=(-days 36500); fi
    openssl ca -batch -config "$work/ca.cnf" -in "$1" -cert "$2" -keyfile "$3" -extensions "$4" \
        -notext -out "$5" "${extra[@]}" 2>/dev/null
}
newkey() {  # newkey <name> <cn>
    openssl req -newkey rsa:2048 -nodes -subj "/CN=$2" -keyout "$work/$1.key" -out "$work/$1.csr" 2>/dev/null
}

openssl req -x509 -newkey rsa:2048 -nodes -days 36500 -subj "/CN=FOSS Chain Root" \
    -addext "basicConstraints=critical,CA:TRUE" -addext "keyUsage=critical,keyCertSign,cRLSign" \
    -keyout "$work/root.key" -out chain_root.pem 2>/dev/null

newkey inter "FOSS Chain Intermediate"
issue "$work/inter.csr" chain_root.pem "$work/root.key" v3_ca "$work/inter.pem"

newkey leaf "FOSS Chain Signer"
issue "$work/leaf.csr" "$work/inter.pem" "$work/inter.key" v3_leaf "$work/leaf.pem"
openssl pkcs12 -export -inkey "$work/leaf.key" -in "$work/leaf.pem" -certfile "$work/inter.pem" \
    -passout pass:test -out chain_leaf.p12

newkey expired "FOSS Expired Signer"
issue "$work/expired.csr" "$work/inter.pem" "$work/inter.key" v3_leaf "$work/expired.pem" \
    20200101000000Z 20210101000000Z
openssl pkcs12 -export -inkey "$work/expired.key" -in "$work/expired.pem" -certfile "$work/inter.pem" \
    -passout pass:test -out chain_expired.p12

newkey notca "FOSS Not A CA"
issue "$work/notca.csr" chain_root.pem "$work/root.key" v3_leaf "$work/notca.pem"
newkey under "FOSS Under Not A CA"
issue "$work/under.csr" "$work/notca.pem" "$work/notca.key" v3_leaf "$work/under.pem"
openssl pkcs12 -export -inkey "$work/under.key" -in "$work/under.pem" -certfile "$work/notca.pem" \
    -passout pass:test -out chain_noca.p12
