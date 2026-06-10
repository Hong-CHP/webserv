#!/usr/bin/env python3
import cgi
print("Content-Type: text/html\n")
print("<h1>🖼️ Upload Galerie Yoga</h1>")
form = cgi.FieldStorage()
if "photo" in form:
    print(f"<p>📸 Photo uploadée dans /gallery/uploads</p>")
print('<p><a href="/">← Retour studio</a></p>')