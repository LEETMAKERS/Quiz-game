# Simple quiz game for clubs fair.

# connect to 192.168.4.1 after connecting to esp32 wifi (name: Quiz, password: quiz1337)

## Available endpoints

### `GET /quiz/register`
Serves the player registration page (`register.html`).

### `GET /quiz/leader_board`
Serves the leaderboard page (`board.html`).

### `GET /quiz/scores`
Returns the saved leaderboard data.

**Response:**
```json
{
  "players": [
    {
      "name": "Mounir",
      "score": 85
    },
    {
      "name": "Youssef",
      "score": 70
    }
  ]
}
```

### `GET /quiz/question?id={player_id}`
Returns the current question assigned to the player.

**Response:**
```json
{
  "question_index": 0,
  "points": 10,
  "question": "What is the unit of electrical resistance?",
  "right": "Ohm",
  "wrong": [
    "Volt",
    "Ampere",
    "Watt"
  ]
}
```

### `POST /quiz/answer?id={player_id}`
Submits the player's answer. The answer is sent as plain text in the request body.

**Request body:**
```text
Ohm
```

**Response:**
```json
{
  "status": "accepted",
  "score": 10,
  "correct": true,
  "question_index": 1
}
```

When the quiz is completed:

```json
{
  "status": "finished",
  "score": 85,
  "correct": true,
  "question_index": 10,
  "message": "Quiz completed!"
}
```

### `POST /quiz/post_name`
Registers a new player. The player's name is sent as plain text in the request body.

**Request body:**
```text
Mounir
```

**Response:**

Status: `201 Created`

Returns the newly registered player's ID as plain text.

```text
0
```

**Possible error responses:**
- `400`: Missing player name.
- `409`: Player name already exists.
