#!/bin/bash

EXE=./bin/prodcons_priority

if [ ! -x "$EXE" ]; then
    echo "Errore: eseguibile $EXE non trovato o non eseguibile."
    exit 1
fi

echo "Test 1: 2 High, 2 Low, 2 Consumers, 10 tasks, buffer 5"
$EXE 2 2 2 10 5
echo "Test 1 completato."

echo "Test 2: 10 High, 2 Low, 6 Consumers, 12 tasks, buffer 3"
$EXE 10 2 6 12 3
echo "Test 2 completato."

echo "Test 3: Solo Low Writers, nessun High Writer"
$EXE 0 3 2 30 10
echo "Test 3 completato."

echo "Test 4: buffer vuoto"
$EXE 2 2 2 50 0
echo "Test 4 completato."

echo "Test 5: 5 High, 1 Low, 5 Consumers, 3 tasks, buffer 10"
$EXE 5 1 5 3 10
echo "Test 5 completato."
