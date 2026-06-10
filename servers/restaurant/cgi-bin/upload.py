#!/usr/bin/env python3

import cgi
import os
from datetime import datetime

print("Content-Type: text/html")
print("Cache-Control: no-cache")
print("")

print("""<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <title>Upload Restaurant</title>
    <style>
        body { font-family: Arial, sans-serif; max-width: 600px; margin: 2rem auto; padding: 1rem; }
        .success { background: #d4edda; color: #155724; padding: 1rem; border-radius: 5px; }
        .info { background: #f8f9fa; padding: 1rem; margin: 1rem 0; border-radius: 5px; }
    </style>
</head>
<body>
    <h1>📤 Upload Restaurant</h1>""")

form = cgi.FieldStorage()

if "file" in form:
    fileitem = form["file"]
    if fileitem.filename:
        print(f"""
    <div class="success">
        <h3>✅ Fichier uploadé avec succès!</h3>
        <p><strong>Nom:</strong> {fileitem.filename}</p>
        <p><strong>Taille:</strong> {len(fileitem.file.read())} octets</p>
        <p><strong>Destination:</strong> /uploads (centralisé restaurant)</p>
        <p><strong>Heure:</strong> {datetime.now().strftime("%H:%M:%S")}</p>
    </div>""")
    else:
        print('<div class="info"><p>❌ Aucun fichier sélectionné</p></div>')
else:
    print('<div class="info"><p>📄 Aucun fichier reçu</p></div>')

# Afficher informations de debug
description = form.getvalue("description", "Pas de description")
print(f"""
    <div class="info">
        <h3>Informations de la requête:</h3>
        <p><strong>Description:</strong> {description}</p>
        <p><strong>Méthode:</strong> {os.environ.get('REQUEST_METHOD', 'Non défini')}</p>
        <p><strong>Content-Type:</strong> {os.environ.get('CONTENT_TYPE', 'Non défini')}</p>
    </div>
    
    <p><a href="/" style="color: #d2691e;">← Retour à l'accueil restaurant</a></p>
</body>
</html>""")