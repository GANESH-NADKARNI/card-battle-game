
#include "crow.h"
#include <random>
#include <vector>
#include <string>
#include <map>
#include <mutex>
#include <memory>
#include <algorithm>
#include <iostream>

enum CardType { ATTACK = 0, DEFEND = 1, HEAL = 2, DODGE = 3 };

struct GameState {
    int playerHP = 200;
    int aiHP = 200;
    std::vector<CardType> playerCards;
    std::vector<CardType> aiCards;
    bool isPlayerTurn;
    bool playerDefending = false;
    bool aiDefending = false;
    bool playerDodging = false;
    bool aiDodging = false;
    bool gameOver = false;
    std::string winner = "";
    std::string lastMessage = "";
};

class GameManager {
private:
    std::map<std::string, std::shared_ptr<GameState>> games;
    std::mutex gamesMutex;
    std::random_device rd;
    std::mt19937 gen;

public:
    GameManager() : gen(rd()) {}

    CardType getRandomCard() {
        std::uniform_int_distribution<> dis(0, 3);
        return static_cast<CardType>(dis(gen));
    }

    std::string generateGameId() {
        std::uniform_int_distribution<> dis(100000, 999999);
        return std::to_string(dis(gen));
    }

    std::string initializeGame() {
        std::lock_guard<std::mutex> lock(gamesMutex);
        
        std::string gameId = generateGameId();
        auto game = std::make_shared<GameState>();
        
        for(int i = 0; i < 3; i++) {
            game->playerCards.push_back(getRandomCard());
            game->aiCards.push_back(getRandomCard());
        }
        
        std::uniform_int_distribution<> dis(0, 1);
        game->isPlayerTurn = dis(gen) == 0;
        game->lastMessage = game->isPlayerTurn ? "You go first!" : "AI goes first!";
        
        games[gameId] = game;
        return gameId;
    }

    crow::json::wvalue getGameState(const std::string& gameId) {
        std::lock_guard<std::mutex> lock(gamesMutex);
        
        crow::json::wvalue response;
        
        if (games.find(gameId) == games.end()) {
            response["error"] = "Game not found";
            return response;
        }
        
        auto game = games[gameId];
        
        response["playerHP"] = game->playerHP;
        response["aiHP"] = game->aiHP;
        response["isPlayerTurn"] = game->isPlayerTurn;
        response["gameOver"] = game->gameOver;
        response["winner"] = game->winner;
        response["message"] = game->lastMessage;
        response["playerDefending"] = game->playerDefending;
        response["playerDodging"] = game->playerDodging;
        
        std::vector<int> playerCardsVec;
        for(auto card : game->playerCards) {
            playerCardsVec.push_back(static_cast<int>(card));
        }
        response["playerCards"] = playerCardsVec;
        
        return response;
    }

    crow::json::wvalue playCard(const std::string& gameId, CardType cardType) {
    std::lock_guard<std::mutex> lock(gamesMutex);
    
    crow::json::wvalue response;
    
    if (games.find(gameId) == games.end()) {
        response["error"] = "Game not found";
        return response;
    }
    
    auto game = games[gameId];
    
    if (game->gameOver || !game->isPlayerTurn) {
        response["error"] = "Cannot play now";
        return response;
    }
    
    processCard(game, cardType, true);
    
    for(auto& card : game->playerCards) {
        if(card == cardType) {
            card = getRandomCard();
            break;
        }
    }
    
    checkWinCondition(game);
    
    // DON'T call getGameState - build response here to avoid double-locking!
    response["playerHP"] = game->playerHP;
    response["aiHP"] = game->aiHP;
    response["isPlayerTurn"] = game->isPlayerTurn;
    response["gameOver"] = game->gameOver;
    response["winner"] = game->winner;
    response["message"] = game->lastMessage;
    response["playerDefending"] = game->playerDefending;
    response["playerDodging"] = game->playerDodging;
    
    std::vector<int> playerCardsVec;
    for(auto card : game->playerCards) {
        playerCardsVec.push_back(static_cast<int>(card));
    }
    response["playerCards"] = playerCardsVec;
    
    return response;
}

crow::json::wvalue aiMove(const std::string& gameId) {
    std::lock_guard<std::mutex> lock(gamesMutex);
    
    crow::json::wvalue response;
    
    if (games.find(gameId) == games.end()) {
        response["error"] = "Game not found";
        return response;
    }
    
    auto game = games[gameId];
    
    if (game->gameOver || game->isPlayerTurn) {
        // Return current state
        response["playerHP"] = game->playerHP;
        response["aiHP"] = game->aiHP;
        response["isPlayerTurn"] = game->isPlayerTurn;
        response["gameOver"] = game->gameOver;
        response["winner"] = game->winner;
        response["message"] = game->lastMessage;
        response["playerDefending"] = game->playerDefending;
        response["playerDodging"] = game->playerDodging;
        
        std::vector<int> playerCardsVec;
        for(auto card : game->playerCards) {
            playerCardsVec.push_back(static_cast<int>(card));
        }
        response["playerCards"] = playerCardsVec;
        return response;
    }
    
    CardType chosenCard;
    
    if (game->aiHP < 70 && hasCard(game->aiCards, HEAL)) {
        chosenCard = HEAL;
    } else if (game->playerDefending && hasCard(game->aiCards, HEAL)) {
        chosenCard = HEAL;
    } else if (hasCard(game->aiCards, ATTACK)) {
        chosenCard = ATTACK;
    } else if (hasCard(game->aiCards, DEFEND)) {
        chosenCard = DEFEND;
    } else {
        std::uniform_int_distribution<> dis(0, 2);
        chosenCard = game->aiCards[dis(gen)];
    }
    
    processCard(game, chosenCard, false);
    
    std::uniform_int_distribution<> dis(0, 2);
    game->aiCards[dis(gen)] = getRandomCard();
    
    checkWinCondition(game);
    
    // Build response without calling getGameState
    response["playerHP"] = game->playerHP;
    response["aiHP"] = game->aiHP;
    response["isPlayerTurn"] = game->isPlayerTurn;
    response["gameOver"] = game->gameOver;
    response["winner"] = game->winner;
    response["message"] = game->lastMessage;
    response["playerDefending"] = game->playerDefending;
    response["playerDodging"] = game->playerDodging;
    
    std::vector<int> playerCardsVec;
    for(auto card : game->playerCards) {
        playerCardsVec.push_back(static_cast<int>(card));
    }
    response["playerCards"] = playerCardsVec;
    
    return response;
}
private:
    bool hasCard(const std::vector<CardType>& cards, CardType type) {
        return std::find(cards.begin(), cards.end(), type) != cards.end();
    }

    void processCard(std::shared_ptr<GameState> game, CardType cardType, bool isPlayer) {
        if (isPlayer) {
            if (cardType == ATTACK) {
                if (game->aiDodging) {
                    game->lastMessage = "AI dodged your attack!";
                    game->aiDodging = false;
                } else {
                    int damage = game->aiDefending ? 14 : 60;
                    game->aiHP = std::max(0, game->aiHP - damage);
                    game->lastMessage = "You dealt " + std::to_string(damage) + " damage!";
                    if (game->aiDefending) {
                        game->lastMessage += " (Reduced by defense)";
                        game->aiDefending = false;
                    }
                }
            } else if (cardType == DEFEND) {
                game->playerDefending = true;
                game->lastMessage = "You are defending!";
            } else if (cardType == HEAL) {
                game->playerHP = std::min(200, game->playerHP + 30);
                game->lastMessage = "You healed 30 HP!";
            } else if (cardType == DODGE) {
                game->playerDodging = true;
                game->lastMessage = "You are ready to dodge!";
            }
        } else {
            if (cardType == ATTACK) {
                if (game->playerDodging) {
                    game->lastMessage = "You dodged the AI's attack!";
                    game->playerDodging = false;
                } else {
                    int damage = game->playerDefending ? 14 : 35;
                    game->playerHP = std::max(0, game->playerHP - damage);
                    game->lastMessage = "AI dealt " + std::to_string(damage) + " damage!";
                    if (game->playerDefending) {
                        game->lastMessage += " (Reduced by defense)";
                        game->playerDefending = false;
                    }
                }
            } else if (cardType == DEFEND) {
                game->aiDefending = true;
                game->lastMessage = "AI played a card...";
            } else if (cardType == HEAL) {
                game->aiHP = std::min(200, game->aiHP + 30);
                game->lastMessage = "AI healed 30 HP!";
            } else if (cardType == DODGE) {
                game->aiDodging = true;
                game->lastMessage = "AI played a card...";
            }
        }
        
        game->isPlayerTurn = !isPlayer;
    }

    void checkWinCondition(std::shared_ptr<GameState> game) {
        if (game->playerHP <= 0) {
            game->gameOver = true;
            game->winner = "AI";
            game->lastMessage = "AI Wins!";
        } else if (game->aiHP <= 0) {
            game->gameOver = true;
            game->winner = "Player";
            game->lastMessage = "You Win!";
        }
    }
};

void addCORS(crow::response& res) {
    res.add_header("Access-Control-Allow-Origin", "*");
    res.add_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
    res.add_header("Access-Control-Allow-Headers", "Content-Type, Accept");
    res.add_header("Access-Control-Max-Age", "86400");
}
int main() {
    crow::SimpleApp app;
    GameManager gameManager;

    // Health check
    CROW_ROUTE(app, "/api/health")
    ([](const crow::request&) {
        crow::json::wvalue data;
        data["status"] = "ok";
        crow::response res(data);
        res.add_header("Access-Control-Allow-Origin", "*");
        res.add_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
        res.add_header("Access-Control-Allow-Headers", "Content-Type");
        return res;
    });

    // Initialize game
    CROW_ROUTE(app, "/api/game/init")
.methods(crow::HTTPMethod::Post)
([&gameManager](const crow::request&) {
    std::cout << "=== INIT ROUTE CALLED ===" << std::endl;
    
    std::string gameId = gameManager.initializeGame();
    auto data = gameManager.getGameState(gameId);
    data["gameId"] = gameId;
    crow::response res(data);
    
    std::cout << "Adding CORS header..." << std::endl;
    res.add_header("Access-Control-Allow-Origin", "*");
    std::cout << "Header added, returning response" << std::endl;
    
    return res;
});

    CROW_ROUTE(app, "/api/game/<string>")
    ([&gameManager](const crow::request&, std::string gameId) {
        auto data = gameManager.getGameState(gameId);
        crow::response res(data);
        res.add_header("Access-Control-Allow-Origin", "*");
        return res;
    });

    CROW_ROUTE(app, "/api/game/<string>/play")
    .methods(crow::HTTPMethod::Post)
    ([&gameManager](const crow::request& req, std::string gameId) {
        auto body = crow::json::load(req.body);
        if (!body) {
            crow::response res(400);
            res.write("Invalid JSON");
            res.add_header("Access-Control-Allow-Origin", "*");
            return res;
        }
        
        int cardType = body["cardType"].i();
        auto data = gameManager.playCard(gameId, static_cast<CardType>(cardType));
        crow::response res(data);
        res.add_header("Access-Control-Allow-Origin", "*");
        return res;
    });

    CROW_ROUTE(app, "/api/game/<string>/ai-move")
    .methods(crow::HTTPMethod::Post)
    ([&gameManager](const crow::request&, std::string gameId) {
        auto data = gameManager.aiMove(gameId);
        crow::response res(data);
        res.add_header("Access-Control-Allow-Origin", "*");
        return res;
    });

    // CATCHALL for OPTIONS - this must be LAST
    CROW_CATCHALL_ROUTE(app)
    ([](crow::response& res) {
        if (res.code == 404) {
            res.code = 204;
        }
        res.add_header("Access-Control-Allow-Origin", "*");
        res.add_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
        res.add_header("Access-Control-Allow-Headers", "Content-Type");
        res.end();
    });

    std::cout << "\n🎮 C++ Game Server with CATCHALL CORS\n\n";
    app.port(8080).multithreaded().run();
}