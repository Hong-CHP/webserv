#!/bin/bash

echo "Content-Type: text/html"
echo "Cache-Control: no-cache"
echo ""

cat << EOF
<!DOCTYPE html>
<html lang="fr">
<head>
    <meta charset="UTF-8">
    <title>Info CGI Bash</title>
    <style>
        body { font-family: Arial, sans-serif; max-width: 800px; margin: 0 auto; padding: 2rem; }
        .info { background: #f0fff0; padding: 1rem; border-left: 4px solid #28a745; }
        .command { background: #2d2d2d; color: #f8f8f2; padding: 1rem; border-radius: 5px; font-family: monospace; }
        .env-var { background: #f9f9f9; padding: 0.5rem; margin: 0.2rem 0; border-radius: 3px; }
    </style>
</head>
<body>
    <h1>🔧 Script CGI Bash</h1>
    <div class="info">
        <p><strong>Date/Heure:</strong> $(date)</p>
        <p><strong>Système:</strong> $(uname -a)</p>
        <p><strong>Shell:</strong> $SHELL</p>
    </div>
    
    <h2>Informations serveur:</h2>
    <div class="env-var"><strong>SERVER_NAME:</strong> ${SERVER_NAME:-Non défini}</div>
    <div class="env-var"><strong>SERVER_PORT:</strong> ${SERVER_PORT:-Non défini}</div>
    <div class="env-var"><strong>REQUEST_METHOD:</strong> ${REQUEST_METHOD:-Non défini}</div>
    <div class="env-var"><strong>QUERY_STRING:</strong> ${QUERY_STRING:-Non défini}</div>
    
    <h2>Processus en cours:</h2>
    <div class="command">
$(ps aux | head -10)
    </div>
    
    <h2>Espace disque:</h2>
    <div class="command">
$(df -h | head -5)
    </div>
    
    <p><a href="/" style="color: #28a745;">← Retour à l'accueil</a></p>
</body>
</html>
EOF