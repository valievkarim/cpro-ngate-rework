; Template for poc-stunnel.sh: loopback-only TLS-in/TLS-out redir.
; PoC --TLS(RSA)--> [lo-in] --plain--> [gost-out] --GOST-TLS--> gateway.
; Single stunnel child owns both services; both die with it. No LAN ports.
; @PORT@ @PORT2@ @CONNECT@ @CIPHERS@ @CA@ @CERT@ @KEY@ @LOG@ substituted.
debug = info
output = @LOG@
syslog = no
foreground = yes
engine = gost
engineDefault = ALL

[lo-in]
accept = 127.0.0.1:@PORT@
connect = 127.0.0.1:@PORT2@
cert = @CERT@
key = @KEY@

[gost-out]
client = yes
accept = 127.0.0.1:@PORT2@
connect = @CONNECT@
ciphers = @CIPHERS@
sslVersionMin = TLSv1.2
sslVersionMax = TLSv1.2
verifyChain = yes
CAfile = @CA@
