
import React, { useState, useEffect } from 'react';
import { Sword, Shield, Heart, Zap } from 'lucide-react';
import './App.css';

const API_URL = 'http://localhost:8080/api';

const CARD_TYPES = {
  0: { name: 'Attack', icon: Sword, color: 'red', value: 60 },
  1: { name: 'Defend', icon: Shield, color: 'blue', value: 25 },
  2: { name: 'Heal', icon: Heart, color: 'green', value: 30 },
  3: { name: 'Dodge', icon: Zap, color: 'yellow', value: 100 }
};

const createSound = (type) => {
  try {
    const audioContext = new (window.AudioContext || window.webkitAudioContext)();
    const oscillator = audioContext.createOscillator();
    const gainNode = audioContext.createGain();
    
    oscillator.connect(gainNode);
    gainNode.connect(audioContext.destination);
    
    switch(type) {
      case 0:
        oscillator.type = 'sawtooth';
        oscillator.frequency.setValueAtTime(200, audioContext.currentTime);
        oscillator.frequency.exponentialRampToValueAtTime(50, audioContext.currentTime + 0.2);
        gainNode.gain.setValueAtTime(0.3, audioContext.currentTime);
        gainNode.gain.exponentialRampToValueAtTime(0.01, audioContext.currentTime + 0.2);
        break;
      case 1:
        oscillator.type = 'sine';
        oscillator.frequency.setValueAtTime(300, audioContext.currentTime);
        oscillator.frequency.setValueAtTime(400, audioContext.currentTime + 0.1);
        gainNode.gain.setValueAtTime(0.2, audioContext.currentTime);
        gainNode.gain.exponentialRampToValueAtTime(0.01, audioContext.currentTime + 0.3);
        break;
      case 2:
        oscillator.type = 'sine';
        oscillator.frequency.setValueAtTime(400, audioContext.currentTime);
        oscillator.frequency.setValueAtTime(800, audioContext.currentTime + 0.2);
        gainNode.gain.setValueAtTime(0.15, audioContext.currentTime);
        gainNode.gain.exponentialRampToValueAtTime(0.01, audioContext.currentTime + 0.3);
        break;
      case 3:
        oscillator.type = 'triangle';
        oscillator.frequency.setValueAtTime(600, audioContext.currentTime);
        oscillator.frequency.setValueAtTime(1000, audioContext.currentTime + 0.1);
        gainNode.gain.setValueAtTime(0.2, audioContext.currentTime);
        gainNode.gain.exponentialRampToValueAtTime(0.01, audioContext.currentTime + 0.15);
        break;
    }
    
    oscillator.start(audioContext.currentTime);
    oscillator.stop(audioContext.currentTime + 0.5);
  } catch (e) {
    console.log('Sound not available');
  }
};

const CardBattleGame = () => {
  const [gameId, setGameId] = useState(null);
  const [playerHP, setPlayerHP] = useState(200);
  const [aiHP, setAiHP] = useState(200);
  const [playerCards, setPlayerCards] = useState([]);
  const [isPlayerTurn, setIsPlayerTurn] = useState(true);
  const [gameStarted, setGameStarted] = useState(false);
  const [gameOver, setGameOver] = useState(false);
  const [winner, setWinner] = useState('');
  const [message, setMessage] = useState('');
  const [playerDefending, setPlayerDefending] = useState(false);
  const [playerDodging, setPlayerDodging] = useState(false);
  const [loading, setLoading] = useState(false);
  const [cardAnimation, setCardAnimation] = useState({ type: null, isPlayer: false });
  const [serverConnected, setServerConnected] = useState(false);

  useEffect(() => {
    fetch(`${API_URL}/health`)
      .then(res => res.json())
      .then(() => setServerConnected(true))
      .catch(() => setServerConnected(false));
  }, []);

  const initializeGame = async () => {
  setLoading(true);
  try {
    const response = await fetch(`${API_URL}/game/init`, {
      method: 'POST',
      // NO HEADERS - this avoids CORS preflight!
    });
    
    if (!response.ok) {
      throw new Error(`HTTP error! status: ${response.status}`);
    }
    
    const data = await response.json();
    
    if (data.error) {
      alert('Error: ' + data.error);
      return;
    }
    
    setGameId(data.gameId);
    updateGameState(data);
    setGameStarted(true);
    
    if (!data.isPlayerTurn) {
      setTimeout(() => triggerAIMove(data.gameId), 1000);
    }
  } catch (error) {
    console.error('Full error:', error);
    alert('Failed to connect to C++ server\n\nMake sure it is running on port 8080!');
  }
  setLoading(false);
};
  const updateGameState = (data) => {
    setPlayerHP(data.playerHP);
    setAiHP(data.aiHP);
    setPlayerCards(data.playerCards || []);
    setIsPlayerTurn(data.isPlayerTurn);
    setGameOver(data.gameOver);
    setWinner(data.winner || '');
    setMessage(data.message || '');
    setPlayerDefending(data.playerDefending || false);
    setPlayerDodging(data.playerDodging || false);
  };

  const playCard = async (cardType) => {
  if (!isPlayerTurn || gameOver || loading) return;
  
  setLoading(true);
  createSound(cardType);
  
  setCardAnimation({ type: cardType, isPlayer: true });
  await new Promise(resolve => setTimeout(resolve, 800));
  setCardAnimation({ type: null, isPlayer: false });
  
  try {
    const response = await fetch(`${API_URL}/game/${gameId}/play`, {
      method: 'POST',
      // NO HEADERS!
      body: JSON.stringify({ cardType })
    });
    
    if (!response.ok) {
      throw new Error(`HTTP error! status: ${response.status}`);
    }
    
    const data = await response.json();
    
    if (data.error) {
      alert('Error: ' + data.error);
      setLoading(false);
      return;
    }
    
    updateGameState(data);
    
    if (!data.gameOver && !data.isPlayerTurn) {
      setTimeout(() => triggerAIMove(gameId), 1000);
    }
  } catch (error) {
    console.error('Play card error:', error);
    alert('Failed to play card');
  }
  
  setLoading(false);
};

  const triggerAIMove = async (currentGameId) => {
  try {
    const response = await fetch(`${API_URL}/game/${currentGameId}/ai-move`, {
      method: 'POST',
      // NO HEADERS!
    });
    
    if (!response.ok) {
      throw new Error(`HTTP error! status: ${response.status}`);
    }
    
    const data = await response.json();
    
    if (data.error) {
      console.error('AI move error:', data.error);
      return;
    }
    
    setCardAnimation({ type: Math.floor(Math.random() * 4), isPlayer: false });
    await new Promise(resolve => setTimeout(resolve, 800));
    setCardAnimation({ type: null, isPlayer: false });
    
    updateGameState(data);
  } catch (error) {
    console.error('AI move failed:', error);
  }
};

  const HPBar = ({ current, max, isPlayer }) => (
    <div className="hp-bar-container">
      <div className="hp-bar-header">
        <span className="hp-label">{isPlayer ? 'You' : 'AI (C++ Server)'}</span>
        <span className="hp-value">{current}/{max}</span>
      </div>
      <div className="hp-bar-bg">
        <div 
          className={`hp-bar-fill ${current > 100 ? 'high' : current > 50 ? 'medium' : 'low'}`}
          style={{ width: `${(current / max) * 100}%` }}
        />
      </div>
    </div>
  );

  const Card = ({ type, onClick, disabled, isAI }) => {
    const card = CARD_TYPES[type];
    const Icon = card.icon;
    
    return (
      <button
        onClick={onClick}
        disabled={disabled || isAI}
        className={`card card-${card.color} ${disabled ? 'disabled' : ''} ${isAI ? 'ai-card' : ''}`}
      >
        {isAI ? (
          <div className="card-mystery">?</div>
        ) : (
          <>
            <Icon size={48} className="card-icon" />
            <span className="card-name">{card.name}</span>
            <span className="card-value">
              {type === 0 ? `${card.value} DMG` : 
               type === 1 ? '60% ↓' :
               type === 2 ? `+${card.value} HP` : 'Dodge'}
            </span>
          </>
        )}
      </button>
    );
  };

  return (
    <div className="game-container">
      <h1 className="game-title">⚔️ Card Battle Arena ⚔️</h1>
      
      {!serverConnected && (
        <div className="server-warning">
          ⚠️ C++ Server not detected! Start: <code>.\backend\build\bin\Release\card_battle_server.exe</code>
        </div>
      )}

      {cardAnimation.type !== null && (
        <div className="card-animation-overlay">
          {cardAnimation.type === 0 && (
            <div className="attack-effect">
              <div className="slash-line slash-1"></div>
              <div className="slash-line slash-2"></div>
              <div className="impact-burst"></div>
            </div>
          )}
          {cardAnimation.type === 1 && (
            <div className="defend-effect">
              <div className="shield-ring"></div>
              <div className="shield-particles">
                {[...Array(8)].map((_, i) => (
                  <div key={i} className="particle" style={{ '--angle': `${i * 45}deg` }}></div>
                ))}
              </div>
            </div>
          )}
          {cardAnimation.type === 2 && (
            <div className="heal-effect">
              {[...Array(12)].map((_, i) => (
                <div key={i} className="heal-particle" style={{
                  '--delay': `${i * 0.1}s`,
                  '--x': `${Math.cos(i * 30 * Math.PI / 180) * 100}px`,
                  '--y': `${Math.sin(i * 30 * Math.PI / 180) * 100}px`
                }}>+</div>
              ))}
              <div className="heal-glow"></div>
            </div>
          )}
          {cardAnimation.type === 3 && (
            <div className="dodge-effect">
              <div className="lightning-bolt bolt-1"></div>
              <div className="lightning-bolt bolt-2"></div>
              <div className="lightning-bolt bolt-3"></div>
              <div className="afterimage afterimage-1"></div>
              <div className="afterimage afterimage-2"></div>
            </div>
          )}
        </div>
      )}

      {!gameStarted ? (
        <div className="start-screen">
          <button 
            onClick={initializeGame} 
            className="start-button"
            disabled={!serverConnected || loading}
          >
            {loading ? 'Connecting to C++ Server...' : 'Start Game'}
          </button>
          {serverConnected && (
            <div className="server-status">
              ✅ Connected to C++ Backend
            </div>
          )}
        </div>
      ) : (
        <div className="game-board">
          <div className="player-section ai-section">
            <HPBar current={aiHP} max={200} isPlayer={false} />
            <div className="cards-container">
              {[0, 1, 2].map((_, index) => (
                <Card key={index} type={0} isAI={true} />
              ))}
            </div>
          </div>

          <div className="message-container">
            <div className="message-box">
              <p className="message-text">{message}</p>
              {!gameOver && (
                <p className="turn-indicator">
                  {loading ? '⏳ Processing...' : isPlayerTurn ? "Your Turn" : "AI's Turn (C++)"}
                </p>
              )}
            </div>
          </div>

          <div className="player-section player-section-user">
            <HPBar current={playerHP} max={200} isPlayer={true} />
            {playerDefending && <div className="status-indicator defending">🛡️ Defending</div>}
            {playerDodging && <div className="status-indicator dodging">⚡ Ready to Dodge</div>}
            <div className="cards-container">
              {playerCards.map((card, index) => (
                <Card 
                  key={index} 
                  type={card} 
                  onClick={() => playCard(card)}
                  disabled={!isPlayerTurn || gameOver || loading}
                />
              ))}
            </div>
          </div>

          {gameOver && (
            <div className="game-over">
              <h2 className="game-over-text">{message}</h2>
              <button onClick={initializeGame} className="play-again-button">
                Play Again
              </button>
            </div>
          )}
        </div>
      )}
    </div>
  );
};

export default CardBattleGame;