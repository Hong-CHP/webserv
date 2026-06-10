#!/usr/bin/env python3

import cgi
import os

print("Content-Type: text/html")
print("")

form = cgi.FieldStorage()

name = form.getvalue("name", "")
email = form.getvalue("email", "")
message = form.getvalue("message", "")

print(f"""<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <title>Message envoyé</title>
    <style>
        body {{ font-family: Arial; max-width: 600px; margin: 2rem auto; padding: 1rem; }}
        .success {{ background: #d4edda; color: #155724; padding: 1rem; border-radius: 5px; }}
    </style>
</head>
<body>
    <h1>Message reçu !</h1>
    <div class="success">
        <p><strong>Nom :</strong> {name}</p>
        <p><strong>Email :</strong> {email}</p>
        <p><strong>Message :</strong> {message}</p>
    </div>
    <p><a href="/">Retour accueil</a></p>
</body>
</html>""")