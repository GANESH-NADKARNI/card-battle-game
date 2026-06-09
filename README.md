# 🃏 Card Battle Game

A turn-based multiplayer card battle game built with **React** and **C++**.

Players receive random cards from four categories and strategically use them to defeat their opponent.

---

# 🎮 Gameplay

Each player starts with:

* 100 Health Points (HP)
* 3 randomly assigned cards

Cards are randomly selected from four categories:

| Card Type  | Description                     |
| ---------- | ------------------------------- |
| ⚔️ Attack  | Damages the opponent            |
| 🛡️ Defend | Reduces incoming damage         |
| ❤️ Heal    | Restores player health          |
| 💨 Dodge   | Avoids the next incoming attack |

The objective is to reduce your opponent's HP to zero before they defeat you.

---

# ✨ Features

* Turn-based combat system
* Random card assignment
* Attack, Defend, Heal, and Dodge mechanics
* Health tracking system
* React frontend interface
* C++ backend server
* Fast game logic processing
* Clean and modular architecture

---

# 🏗️ Architecture

```text
┌─────────────────────┐
│    React Frontend   │
│     Vite + JSX      │
└──────────┬──────────┘
           │
           │ HTTP Requests
           ▼
┌─────────────────────┐
│    C++ Backend      │
│   Crow + Asio API   │
└──────────┬──────────┘
           │
           ▼
┌─────────────────────┐
│    Game Engine      │
│  Card Battle Logic  │
└─────────────────────┘
```

---

# 📂 Project Structure

```text
cgame/
│
├── backend/
│   ├── src/
│   │   └── main.cpp
│   ├── CMakeLists.txt
│   └── vcpkg.json
│
├── frontend/
│   ├── src/
│   │   ├── App.jsx
│   │   ├── App.css
│   │   └── index.jsx
│   │
│   ├── public/
│   ├── package.json
│   └── vite.config.js
│
├── .gitignore
└── README.md
```

---

# 🚀 Installation

## Clone Repository

```bash
git clone https://github.com/GANESH-NADKARNI/card-battle-game.git
cd cgame
```

---

# Backend Setup

## Install Dependencies

```bash
vcpkg install
```

Dependencies:

* Crow
* Asio

---

## Build Backend

```bash
cd backend

cmake -B build
cmake --build build --config Release
```

---

## Run Backend

```bash
.\build\bin\Release\card_battle_server.exe
```

The backend server will start and wait for frontend requests.

---

# Frontend Setup

```bash
cd frontend

npm install
npm run dev
```

Frontend runs on:

```text
http://localhost:5173
```

---

# 🎴 Card Types

## ⚔️ Attack

Deals damage to the opponent.

Example:

```text
Player HP: 100
Attack Damage: 20

Result:
Player HP: 80
```

---

## 🛡️ Defend

Reduces incoming attack damage.

Example:

```text
Incoming Damage: 20
Defense Value: 10

Final Damage: 10
```

---

## ❤️ Heal

Restores health points.

Example:

```text
Current HP: 60
Heal Amount: 25

New HP: 85
```

---

## 💨 Dodge

Avoids the next incoming attack.

Example:

```text
Incoming Attack: 30

Dodge Activated

Damage Taken: 0
```

---

# 🎮 Example Match

```text
Player 1 Cards:
- Attack
- Heal
- Dodge

Player 2 Cards:
- Attack
- Defend
- Heal

Turn 1:
Player 1 uses Attack

Turn 2:
Player 2 uses Defend

Turn 3:
Player 1 uses Heal

Winner:
Player 1
```

---

# 🛠️ Technologies Used

### Frontend

* React
* Vite
* JavaScript
* CSS

### Backend

* C++
* Crow
* Asio
* CMake
* vcpkg

---

# 🔮 Future Improvements

* AI opponent
* Online multiplayer
* Match history
* Ranking system
* Sound effects
* Animations
* Special cards
* Tournament mode
* Real-time matchmaking
* Mobile support

---

# 👨‍💻 Author

Ganesh Nadkarni

Built as a learning project to explore game development, React frontend development, C++ backend development, and client-server architecture.
