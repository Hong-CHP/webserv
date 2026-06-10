#!/usr/bin/env python3

import os

print("Content-Type: application/json")
print("Cache-Control: no-cache")
print("")

print('{"menu": [')
print('  {"name": "Pizza Margherita", "price": "12€"},')
print('  {"name": "Pâtes Carbonara", "price": "14€"},')
print('  {"name": "Salade César", "price": "8€"}')
print(']}')