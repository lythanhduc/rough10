# Technical Specifications

# Application Overview and Objectives

The application is a web port of a simple arcade-style, side-scroller fighter plane shooter built in C++. The player controls the fighter jet using their keyboard inputs, and the objective is to survive as long as possible without getting hit by enemies’ attacks. The player is also able to shoot back, destroying the enemy jets.

The objective of this project is to compile the game into WebAssembly using Emscripten, allowing it to run in a web environment. The application is also hosted within an Electron desktop application. An online leaderboard is implemented to record player scores and display the top 10 rankings.

# Application Architecture

## Game Rendering and Audio

Raylib is the multimedia library used to develop the game, while C++ is the language the game is written in.

- Three main raylib functions are used to handle enemies’, bullets’ and player’s movement on a window :
  - `LoadTexture()` loads selected texture from Raylib onto the GPU.
  - `UnloadTexture()` unloads selected texture from Raylib from the GPU - used to avoid memory overloading.
  - `DrawTexture()` draws selected texture onto the window using coordinates.
    - In order to simulate movement, `DrawTexture()` is repeatedly called with changing variables.
  - Other Functions included are :
    - `DrawTextureEx()` is used to draw the background onto the window
    - `PlaySound()` is used to play an audio
    - `LoadSound()` loads an entire selected audio
    - `LoadMusicStream()` is used to stream audio data

## Game Logic and Input Handling

- Players’ interactions with the application is heavily reliant on the `IsKeyPressed()` function while the enemyManager - an object of the EnemyManager class - handles enemy behaviours : spawning, shooting and “dying”
- EnemyManager class :
  - `spawnEnemy()` gets a random value from 1 to 3 and spawn an enemy with corresponding type
  - `getKills()` return `m_kills` variable that keeps track of the player’s kill count
  - `handleBulletCollisions()`, `handleEnemyShooting()` and `handlePlayerHit()` handle the respective events
  - `resetKills()` clear all spawned in enemies when the player dies

## WebAssembly Integration

Emscripten is used to compile the original C++ game into a format compatible with web environments. The compilation process involves building Raylib for the web platform and then compiling the game's C++ source files using the Emscripten compiler (`em++`).

- Build raylib for the web : `cd raylib/src`

`make PLATFORM=PLATFORM_WEB`

The Emscripten compiler then generates the JavaScript and WebAssembly output files, and the files serve the below purposes:

- **WebAssembly (`.wasm`):** Contains the compiled game code and instructions executed by the browser's WebAssembly runtime.
- **JavaScript (`.js`):** Provides the runtime functionality required to load the WebAssembly module and interact with browser APIs.
- **HTML (`.html`):** Provides the page structure and canvas used to display the game.

### Electron and Node.js Integration

Electron is used to package and run the web-based game as a desktop application.

A Node.js server using Express serves the generated game files locally. Electron then loads the game through its local HTTP address.

The HTML canvas displays the game, while CSS and JavaScript control its presentation within the Electron window.

The game uses an internal resolution of 1920 × 1080. Its displayed dimensions are adjusted to fit the available window space while maintaining the original aspect ratio.

**Leaderboard Implementation**

**Overview**

The leaderboard connects the raylib web game to a Node.js/Express server. Player scores are stored in MongoDB, and the top 10 rankings are displayed on the GAME OVER screen.

**Client Side**

The client code is separated into Leaderboard.h and Leaderboard.cpp. These files handle player name input, score submission, fetching rankings, and drawing the leaderboard panel.

The player enters a name on the TITLE screen, with a maximum length of 12 characters. If the name is empty, “Player” is used as the default name.

When the game ends, the game automatically submits the result to the leaderboard. It sends two pieces of information:

- **Player name** — the name entered on the TITLE screen.
- **Final score** — the number of enemies defeated during the game.

In the web build, Leaderboard.cpp uses Emscripten `fetch()` to send the name and score to the server. After the submission finishes, it fetches the latest top 10 rankings and displays them in the leaderboard panel.

The player can press **R** to restart with the same name or **T** to return to the TITLE screen and change the name.

**MongoDB Database Integration**

**Database Setup**

MongoDB Atlas was selected as the cloud database solution for implementing the game's online leaderboard. A cluster named rough103 was created, with a database named RaylibLeaderboard used to store player scores.

A database user with read and write permissions was configured to allow the application to access and modify leaderboard records. Network access was also configured through MongoDB Atlas to allow connections from different IP addresses.

To protect database credentials, the MongoDB connection string was stored in a `.env` file within the server directory rather than being directly written into the source code. The `.env` file was also excluded from the shared project files through `.gitignore`.

**Database Connection and Schema**

Mongoose was used to establish the connection between the Node.js server and MongoDB Atlas. A separate `database.js` file was created to handle the connection process, allowing the server to verify its database connection before starting.

A score schema was implemented in `models/score.js` to define the structure of leaderboard records. Each record contains the player's name, their score, and a timestamp indicating when the score was submitted.

The player's name is stored as a string with a maximum length of 12 characters, while the score is stored as a number with a minimum value of zero. The timestamp is automatically generated when a new record is created.

**Leaderboard API and Data Management**

Two API endpoints were implemented in the Express server to manage leaderboard data.

The `POST /leaderboard` endpoint handles score submissions. It receives the player's name and score in JSON format and validates the submitted information before processing it. The server retrieves the existing top 10 scores to determine whether the new score qualifies for the leaderboard. If it qualifies, the record is saved to MongoDB. Scores outside the top 10 are subsequently removed to maintain a maximum of 10 leaderboard entries.

The `GET /leaderboard` endpoint retrieves the current leaderboard. Records are sorted by score in descending order, with earlier submissions taking priority when scores are equal. The endpoint returns the results in JSON format and supports a configurable limit of up to 10 entries.

**Functional Requirements:**

**Game Mechanics:**

- Player must be able to shoot and kill enemies
- Player must be able to move using the arrow keys
- Enemies must spawn randomly with 3 distinct models
- Player and enemy collision must cause an instant game over
- Player and enemies must die in one hit

**Leaderboard:**

- The player must be able to input a name for the leaderboard
- The leaderboard must be able to update without closing the electron window or restarting the server.
