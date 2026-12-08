#!/bin/bash
OWNER="cccccccckkkkkrrrrrr"
NAME="ksiakdiapfksjxokeoalfjqiofnsiof"
TOKEN=$(gh auth token)
RUN_ID=$(curl -s -H "Authorization: Bearer $TOKEN" "https://api.github.com/repos/$OWNER/$NAME/actions/runs" | jq -r '.workflow_runs[0].id')
while [ "$(curl -s -H "Authorization: Bearer $TOKEN" "https://api.github.com/repos/$OWNER/$NAME/actions/runs/$RUN_ID" | jq -r '.status')" != "completed" ]; do sleep 2; done
ART_URL=$(curl -s -H "Authorization: Bearer $TOKEN" "https://api.github.com/repos/$OWNER/$NAME/actions/runs/$RUN_ID/artifacts" | jq -r '.artifacts[0].archive_download_url')
curl -L -H "Authorization: Bearer $TOKEN" "$ART_URL" -o /sdcard/dcow.zip
unzip -o /sdcard/dcow.zip -d /sdcard/
mv /sdcard/dcow /sdcard/dcow_bin 2>/dev/null || true
chmod 755 /sdcard/dcow_bin 2>/dev/null || chmod 755 /sdcard/dcow
rm /sdcard/dcow.zip
