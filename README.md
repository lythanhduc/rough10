# rough10
The application is a web port of a simple arcade-style, side-scroller fighter plane shooter built in C++. The player controls the fighter jet using their keyboard inputs, and the objective is to survive as long as possible without getting hit by enemies’ attacks. The player is also able to shoot back, destroying the enemy jets.

The objective of this project are:
Compilation of the game into WebAssembly using Emscripten
Implementation of IPC functionality via Electron 
Implement a leaderboard feature that persists across the server using MongoDB as our database

Prerequisites & build tools:
Emscripten - compilation of our game written in C++ to Node.js
Electron - 
WebAssembly -
MongoDB -


How to Build & Run:
Step 1: Clone this Github repository to the system
Step 2: Open a Node command prompt, change directory to server subdirectory located in the game build, enter: node server.js
Step 3: Open a second Node command prompt, change directory to electron subdirectory in the game build, enter: npm start

Common issues:
1. Make sure electron is installed within the second Node command prompt, using: npm install --save-dev electron
