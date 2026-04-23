# AI Cooking Assistant

Desktop application written in C++ with Qt that generates recipes using a local AI model running through Ollama and presents nutritional values on a bar chart.

## Features

- recipe generation based on user-provided ingredients
- selection of dish type
- number of servings
- vegetarian option
- alternative recipe generation
- extraction of nutritional values from generated text
- bar chart for:
  - protein
  - carbohydrates
  - fat
  - fiber

## Technologies

- C++
- Qt 6
- Qt Widgets
- Qt Network
- Qt Charts
- Ollama
- Bielik model

## How it works

The user enters ingredients and selects recipe parameters.  
The application sends a prompt to the local Ollama API, receives the generated recipe, displays it in the interface, extracts nutritional values, and shows them on a chart.

## Requirements

- Qt 6 with Widgets, Network and Charts modules
- Ollama installed
- local model:
  `SpeakLeash/bielik-11b-v3.0-instruct:Q4_K_M`

## Running

1. Start Ollama with the Bielik model.
2. Run the application from Qt Creator or as a standalone `.exe`.
3. Enter ingredients and generate a recipe.

## Project purpose

The project was created for university coursework. Its purpose is to combine a Qt desktop interface with a local language model and basic data visualization.
