#!/data/data/com.termux/files/usr/bin/bash
OWNER="cccccccckkkkkrrrrrr"
NAME="ksiakdiapfksjxokeoalfjqiofnsiof"
TOKEN=$(gh auth token)

echo "[*] Ожидание запуска сборки..."
RUN_ID=""
while [ -z "$RUN_ID" ] || [ "$RUN_ID" == "null" ]; do
    sleep 3
    RUN_ID=$(curl -s -H "Authorization: Bearer $TOKEN" "https://api.github.com/repos/$OWNER/$NAME/actions/runs" | jq -r '.workflow_runs[0].id')
done

echo "[*] Сборка найдена: ID $RUN_ID. Ожидание завершения..."
while true; do
    STATUS=$(curl -s -H "Authorization: Bearer $TOKEN" "https://api.github.com/repos/$OWNER/$NAME/actions/runs/$RUN_ID" | jq -r '.status')
    CONCLUSION=$(curl -s -H "Authorization: Bearer $TOKEN" "https://api.github.com/repos/$OWNER/$NAME/actions/runs/$RUN_ID" | jq -r '.conclusion')
    if [ "$STATUS" == "completed" ]; then
        if [ "$CONCLUSION" == "success" ]; then
            echo "[+] Сборка успешна!"; break
        else
            echo "[-] Сборка упала! Статус: $CONCLUSION"; exit 1
        fi
    fi
    sleep 5
done

echo "[*] Скачивание артефакта..."
ART_URL=$(curl -s -H "Authorization: Bearer $TOKEN" "https://api.github.com/repos/$OWNER/$NAME/actions/runs/$RUN_ID/artifacts" | jq -r '.artifacts[0].archive_download_url')
curl -L -H "Authorization: Bearer $TOKEN" "$ART_URL" -o /sdcard/bin.zip
unzip -o /sdcard/bin.zip -d /sdcard/binaries/

# Копируем на карту, чтобы rish мог их прочитать
cp /sdcard/binaries/dcow /sdcard/dcow_new
cp /sdcard/binaries/run-as /sdcard/run-as_new
echo "[+] Готово! Бинарники: /sdcard/dcow_new и /sdcard/run-as_new"
rm /sdcard/bin.zip
