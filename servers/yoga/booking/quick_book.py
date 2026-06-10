#!/usr/bin/env python3

import cgi
import os
from datetime import datetime

print("Content-Type: text/html")
print("Cache-Control: no-cache")
print("")

print("""<!DOCTYPE html>
<html lang="fr">
<head>
    <meta charset="UTF-8">
    <title>Réservation Yoga</title>
    <style>
        body { font-family: Arial, sans-serif; max-width: 600px; margin: 2rem auto; padding: 1rem; background: #e8f5e8; }
        .success { background: #d4edda; color: #155724; padding: 1rem; border-radius: 5px; margin: 1rem 0; }
        .info { background: #f8f9fa; padding: 1rem; margin: 1rem 0; border-radius: 5px; }
    </style>
</head>
<body>
    <h1>🧘‍♀️ Réservation de cours</h1>""")

form = cgi.FieldStorage()

if form:
    course = form.getvalue("course", "Non spécifié")
    email = form.getvalue("email", "Non spécifié")
    
    print(f"""
    <div class="success">
        <h3>✅ Réservation confirmée!</h3>
        <p><strong>Cours :</strong> {course}</p>
        <p><strong>Email :</strong> {email}</p>
        <p><strong>Heure :</strong> {datetime.now().strftime("%H:%M:%S")}</p>
        <p><strong>Upload path :</strong> booking/uploads</p>
    </div>""")
else:
    print('<div class="info"><p>❌ Aucune donnée reçue</p></div>')

print("""
    <p><a href="/" style="color: #4a90e2;">← Retour studio</a></p>
</body>
</html>""")