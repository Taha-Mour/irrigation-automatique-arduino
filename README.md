# Système d'irrigation automatique

Projet de fin d'études (FSBM Casablanca, 2025) : arrosage piloté par un Arduino Uno
à partir de la température de l'air et de l'humidité du sol.

## Matériel et câblage

| Élément | Broche |
|---|---|
| Capteur DHT11 (température) | D2 |
| Capteur d'humidité du sol | A0 |
| Relais de la pompe | D7 |
| Buzzer | D8 |
| Écran LCD 16x2 I2C (adresse 0x27) | SDA / SCL |

## Logique de commande

| Condition (évaluée dans cet ordre) | Arrosage |
|---|---|
| Température >= 40 °C | 8 s |
| Température >= 35 °C et humidité du sol < 70 % | 5 s |
| Humidité du sol < 40 % | 5 s |
| Sinon | aucun |

Après un arrosage, le buzzer sonne 2 s. La mesure reprend après 10 s de pause.

## Installation

Bibliothèques : `DHT sensor library` (Adafruit) et `LiquidCrystal_I2C`.
Ouvrir `irrigation_automatique.ino` dans l'IDE Arduino, choisir la carte Uno, téléverser.

## Limites et pistes d'amélioration

- L'humidité du sol est une conversion linéaire de la plage brute, sans calibration sol sec / sol saturé.
- Les `delay()` bloquent la lecture des capteurs pendant l'arrosage ; une version avec `millis()` l'éviterait.
