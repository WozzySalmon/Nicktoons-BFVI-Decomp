#!/bin/sh
# Install the dashboard's systemd units on this machine (run as root):
#   bfvi-dashboard-http.service  serves $DIR/site on the Tailscale address, port 8001
#   bfvi-dashboard.path          watches build/GU6E78/report.json (written at the end
#                                of every ninja run) and starts...
#   bfvi-dashboard.service       ...tools/dashboard.py, which rebuilds the page
# Re-run after moving the repo. Remove: systemctl disable --now bfvi-dashboard-http
# bfvi-dashboard.path; rm /etc/systemd/system/bfvi-dashboard*.
set -e
REPO=$(cd "$(dirname "$0")/.." && pwd)
DIR=${BFVI_DASHBOARD_DIR:-/root/projects/bfvi-dashboard}
ADDR=${BFVI_DASHBOARD_ADDR:-$(tailscale ip -4 | head -1)}
PORT=${BFVI_DASHBOARD_PORT:-8001}
mkdir -p "$DIR/site"

cat > /etc/systemd/system/bfvi-dashboard-http.service <<EOF
[Unit]
Description=Nicktoons: Battle for Volcano Island decomp dashboard (static files on Tailscale)
After=network-online.target tailscaled.service
Wants=network-online.target

[Service]
ExecStart=/usr/bin/python3 -m http.server $PORT --bind $ADDR --directory $DIR/site
Restart=always
RestartSec=10

[Install]
WantedBy=multi-user.target
EOF

cat > /etc/systemd/system/bfvi-dashboard.service <<EOF
[Unit]
Description=Rebuild the Nicktoons: Battle for Volcano Island decomp dashboard
# Batch tools run many builds in a row; with systemd's default start limit
# (5 starts in 10 s) the watcher gives up for good. A rebuild takes ~1 s.
StartLimitIntervalSec=0

[Service]
Type=oneshot
Environment=HOME=/root BFVI_DASHBOARD_DIR=$DIR
WorkingDirectory=$REPO
Nice=19
ExecStart=/usr/bin/python3 $REPO/tools/dashboard.py
EOF

cat > /etc/systemd/system/bfvi-dashboard.path <<EOF
[Unit]
Description=Rebuild the BFVI dashboard after each build

[Path]
PathChanged=$REPO/build/GU6E78/report.json
Unit=bfvi-dashboard.service

[Install]
WantedBy=multi-user.target
EOF

systemctl daemon-reload
systemctl enable --now bfvi-dashboard-http.service bfvi-dashboard.path
systemctl start bfvi-dashboard.service
echo "dashboard: http://$ADDR:$PORT/"
