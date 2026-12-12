#!/bin/bash
# Trace full daemon-child story after reading console_client.ini.
apt-get update -qq && apt-get install -y -qq libglib2.0-0 libfontconfig1 iproute2 strace python3 > /dev/null 2>&1
mkdir -p /lab
cp /e2/ngatetun /lab/ngatetun
cp /e2/service.ini /lab/service.ini
chmod +x /lab/ngatetun
printf '%s\n' 'url=https://127.0.0.1:8443' 'verbose=5' > /lab/console_client.ini
cd /lab && strace -f -o /lab/st.log ./ngatetun -D -v
sleep 3
echo STORY
python3 - <<'EOF'
import re
lines = open('/lab/st.log', errors='replace').read().splitlines()
# find pid that opened console_client.ini
reader = None
for ln in lines:
    if 'console_client.ini' in ln and 'O_RDONLY' in ln:
        reader = ln.split()[0]
        break
print('READER_PID=' + str(reader))
if reader:
    story = [ln for ln in lines if ln.startswith(reader + ' ')]
    # compress: drop localtime/getuid/futex noise
    filt = [ln for ln in story if not re.search(r'localtime|geteuid|getuid|futex|eventfd|madvise|rt_sig', ln)]
    print('TOTAL=' + str(len(story)) + ' FILTERED=' + str(len(filt)))
    for ln in filt[-70:]:
        print(ln[:220])
EOF
