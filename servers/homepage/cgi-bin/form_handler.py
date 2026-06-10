#!/usr/bin/env python3

import os
import sys
import cgi
import cgitb
from datetime import datetime

# Activer le debug CGI
cgitb.enable()

print("Content-Type: text/html")
print("Cache-Control: no-cache")
print("")

print("""<!DOCTYPE html>
<html lang="fr">
<head>
    <meta charset="UTF-8">
    <title>Traitement du formulaire</title>
    <style>
        body { font-family: Arial, sans-serif; max-width: 800px; margin: 0 auto; padding: 2rem; }
        .success { background: #d4edda; color: #155724; padding: 1rem; border-radius: 5px; border-left: 4px solid #28a745; }
        .data { background: #f8f9fa; padding: 1rem; border-radius: 5px; margin: 1rem 0; }
        .file-info { background: #e2e3e5; padding: 0.5rem; margin: 0.5rem 0; border-radius: 3px; }
    </style>
</head>
<body>
    <h1>📝 Traitement du formulaire</h1>
    <div class="success">
        <p><strong>Formulaire reçu avec succès!</strong></p>
        <p>Traité le: """ + datetime.now().strftime("%Y-%m-%d %H:%M:%S") + """</p>
    </div>
    
    <h2>Données reçues:</h2>""")

# Traitement des données du formulaire
form = cgi.FieldStorage()

if form:
    print('    <div class="data">')
    for field in form.keys():
        if field != "file":  # On traite les fichiers séparément
            value = form[field].value
            print(f'        <p><strong>{field}:</strong> {value}</p>')
    print('    </div>')
    
    # Traitement des fichiers uploadés
    if "file" in form:
        fileitem = form["file"]
        if fileitem.filename:
            print('    <h3>Fichier uploadé:</h3>')
            print('    <div class="file-info">')
            print(f'        <p><strong>Nom:</strong> {fileitem.filename}</p>')
            print(f'        <p><strong>Type:</strong> {fileitem.type or "Non spécifié"}</p>')
            
            # Lire et afficher les premières lignes du fichier
            content = fileitem.file.read()
            file_size = len(content)
            print(f'        <p><strong>Taille:</strong> {file_size} octets</p>')
            
            # Sauvegarder le fichier
            upload_dir = "../cgi-uploads"
            if not os.path.exists(upload_dir):
                os.makedirs(upload_dir)
            
            file_path = os.path.join(upload_dir, fileitem.filename)
            try:
                with open(file_path, 'wb') as f:
                    f.write(content)
                print(f'        <p><strong>✅ Fichier sauvegardé:</strong> {file_path}</p>')
            except Exception as e:
                print(f'        <p><strong>❌ Erreur sauvegarde:</strong> {str(e)}</p>')
            
            print('    </div>')
else:
    print('    <p>Aucune donnée reçue.</p>')

print("""
    <h2>Informations de la requête:</h2>
    <div class="data">""")

env_info = [
    ('Méthode', os.environ.get('REQUEST_METHOD', 'Non défini')),
    ('Content-Type', os.environ.get('CONTENT_TYPE', 'Non défini')),
    ('Content-Length', os.environ.get('CONTENT_LENGTH', 'Non défini')),
    ('User-Agent', os.environ.get('HTTP_USER_AGENT', 'Non défini')[:100] + '...' if os.environ.get('HTTP_USER_AGENT', '') else 'Non défini')
]

for label, value in env_info:
    print(f'        <p><strong>{label}:</strong> {value}</p>')

print("""    </div>
    
    <div style="margin-top: 2rem;">
        <a href="/" style="color: #007acc; text-decoration: none;">← Retour à l'accueil</a> |
        <a href="/contact.html" style="color: #007acc; text-decoration: none;">Nouveau formulaire</a>
    </div>
</body>
</html>""")