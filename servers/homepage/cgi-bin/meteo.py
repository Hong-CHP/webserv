#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import os
import urllib.request
import urllib.parse
import json
from datetime import datetime

# Headers HTTP (OBLIGATOIRE pour CGI)
print("Content-Type: text/html; charset=utf-8")
print()

# Récupère les paramètres GET
query_string = os.environ.get('QUERY_STRING', '')
params = urllib.parse.parse_qs(query_string)
ville = params.get('ville', ['Paris'])[0]
format_type = params.get('format', ['html'])[0]

# HTML Header
print("""
<!DOCTYPE html>
<html lang="fr">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <meta http-equiv="refresh" content="300">
    <title>Météo - """ + ville + """</title>
    <style>
        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            margin: 0;
            padding: 20px;
            min-height: 100vh;
            display: flex;
            justify-content: center;
            align-items: center;
        }
        .container {
            background: white;
            border-radius: 20px;
            padding: 40px;
            box-shadow: 0 20px 60px rgba(0,0,0,0.3);
            max-width: 600px;
            width: 100%;
        }
        h1 {
            color: #667eea;
            text-align: center;
            margin: 0 0 30px 0;
        }
        .meteo-box {
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            color: white;
            padding: 30px;
            border-radius: 15px;
            margin: 20px 0;
        }
        .temperature {
            font-size: 48px;
            font-weight: bold;
            text-align: center;
            margin: 20px 0;
        }
        .info {
            display: flex;
            justify-content: space-around;
            margin: 20px 0;
            flex-wrap: wrap;
        }
        .info-item {
            text-align: center;
            padding: 10px;
        }
        .info-item .label {
            font-size: 12px;
            opacity: 0.8;
            text-transform: uppercase;
        }
        .info-item .value {
            font-size: 24px;
            font-weight: bold;
            margin-top: 5px;
        }
        .search-form {
            display: flex;
            gap: 10px;
            margin: 20px 0;
        }
        .search-form input {
            flex: 1;
            padding: 12px;
            border: 2px solid #667eea;
            border-radius: 8px;
            font-size: 16px;
        }
        .search-form button {
            padding: 12px 24px;
            background: #667eea;
            color: white;
            border: none;
            border-radius: 8px;
            font-size: 16px;
            cursor: pointer;
            font-weight: bold;
        }
        .search-form button:hover {
            background: #5568d3;
        }
        .timestamp {
            text-align: center;
            color: #666;
            font-size: 14px;
            margin-top: 20px;
        }
        .error {
            background: #ff4444;
            color: white;
            padding: 20px;
            border-radius: 10px;
            margin: 20px 0;
            text-align: center;
        }
        .ascii-art {
            background: #f5f5f5;
            padding: 20px;
            border-radius: 10px;
            overflow-x: auto;
            margin: 20px 0;
        }
        .ascii-art pre {
            margin: 0;
            font-family: monospace;
            font-size: 12px;
            color: #333;
        }
    </style>
</head>
<body>
    <div class="container">
        <h1>🌤️ Météo en temps réel</h1>
""")

# Formulaire de recherche
print(f"""
        <form class="search-form" method="GET">
            <input type="text" name="ville" placeholder="Entrez une ville..." value="{ville}">
            <button type="submit">🔍 Rechercher</button>
        </form>
""")

try:
    # API wttr.in (gratuite, pas de clé nécessaire)
    url = f"https://wttr.in/{urllib.parse.quote(ville)}?format=j1"

    req = urllib.request.Request(url)
    req.add_header('User-Agent', 'Mozilla/5.0')

    with urllib.request.urlopen(req, timeout=5) as response:
        data = json.loads(response.read().decode('utf-8'))

    # Extraire les données
    current = data['current_condition'][0]
    temp_c = current['temp_C']
    feels_like = current['FeelsLikeC']
    humidity = current['humidity']
    wind_speed = current['windspeedKmph']
    weather_desc = current['weatherDesc'][0]['value']

    # Afficher la météo
    print(f"""
        <div class="meteo-box">
            <h2 style="margin: 0 0 10px 0; text-align: center;">📍 {ville}</h2>
            <div class="temperature">
                {temp_c}°C
            </div>
            <p style="text-align: center; font-size: 20px; margin: 10px 0;">
                {weather_desc}
            </p>

            <div class="info">
                <div class="info-item">
                    <div class="label">Ressenti</div>
                    <div class="value">{feels_like}°C</div>
                </div>
                <div class="info-item">
                    <div class="label">Humidité</div>
                    <div class="value">{humidity}%</div>
                </div>
                <div class="info-item">
                    <div class="label">Vent</div>
                    <div class="value">{wind_speed} km/h</div>
                </div>
            </div>
        </div>
    """)

    # Afficher l'art ASCII (optionnel)
    try:
        ascii_url = f"https://wttr.in/{urllib.parse.quote(ville)}?0T"
        with urllib.request.urlopen(ascii_url, timeout=3) as ascii_response:
            ascii_art = ascii_response.read().decode('utf-8')
            print(f"""
                <div class="ascii-art">
                    <pre>{ascii_art}</pre>
                </div>
            """)
    except:
        pass

except Exception as e:
    print(f"""
        <div class="error">
            ❌ Erreur : Impossible de récupérer la météo pour "{ville}"
            <br><br>
            <small>Vérifiez le nom de la ville ou réessayez plus tard.</small>
        </div>
    """)

# Timestamp
now = datetime.now().strftime("%d/%m/%Y %H:%M:%S")
print(f"""
        <div class="timestamp">
            ⏰ Dernière mise à jour : {now}
            <br>
            <small>Page rafraîchie automatiquement toutes les 5 minutes</small>
        </div>

        <div style="text-align: center; margin-top: 20px;">
            <a href="/cgi-bin/" style="color: #667eea; text-decoration: none;">← Retour aux CGI</a>
        </div>
    </div>
</body>
</html>
""")
