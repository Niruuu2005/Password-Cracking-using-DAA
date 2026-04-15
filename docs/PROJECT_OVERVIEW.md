# Project Overview

## Project title
PassBound Lab

## Short description
PassBound Lab is an educational web application that simulates constrained password cracking using Backtracking, Branch and Bound, and heuristic search. It wraps a C++ algorithm engine inside a simple web application so the project is both technically sound and easy to present.

## Core objective
The goal is not to build a real password attack tool. The goal is to show how different search strategies behave under constraints and how heuristics reduce practical effort even when the worst-case complexity remains exponential.

## What the user can do
- define password rules
- set a target password
- run the simulation in a browser
- compare strategies
- inspect top-K ranked guesses
- read complexity and NP-style discussion

## Why the project is structured this way
- **C++** keeps the core algorithm clear and efficient
- **Flask** keeps backend integration simple
- **Vanilla frontend** keeps the UI understandable for demo and viva
- **Docs folder** ensures the assignment is covered in both implementation and theory

## Success criteria
A successful project should:
1. run in a browser
2. call the C++ engine from the backend
3. display strategy comparison clearly
4. explain complexity honestly
5. discuss NP carefully without making incorrect claims
6. remain simple enough for academic presentation
