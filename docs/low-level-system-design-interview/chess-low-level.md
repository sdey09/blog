# Chess: LLD Delivery Framework  
  
### 1. Requirements (~ 5 minutes)  
  
Every low-level design interview begins with a prompt.  
We have to make the design around it.  
  
- Primary capabilities  
- Rules and Completion  
- Error handling  
- Scope Boundaries  
  
For Chess:  
  
```  
Requirements:  
1. Two players (white and black) alternate turns on an 8x8 board, white moves first.  
2. Each piece (King, Queen, Rook, Bishop, Knight, Pawn) moves according to its own rule.  
3. A move can capture an opponent's piece. A player cannot capture their own piece.  
4. Rook, Bishop and Queen cannot jump over other pieces. The Knight can.  
5. A move that leaves the mover's own king in check is illegal.  
6. The game ends in checkmate (in check with no legal move) or stalemate (not in check with no legal move).  
7. Invalid moves should be rejected (empty square, opponent's piece, illegal move, acting after the game is over).  
8. The system should provide a way to query the current player, the game status and the board.  
  
Out of Scope:  
- UI/rendering layer (only a console print)  
- AI opponent or move suggestions  
- Networked multiplayer  
- Timers / chess clock  
- Draw rules (fifty-move, threefold repetition, insufficient material)  
- Castling, en passant, promotion (extensions, see section 5)  
- Undo/redo functionality  
```  
  
### 2. Entities and Relationships ( ~ 3 minutes )  
  
- Identify Entities  
    It's helpful to apply a simple filter  
  - If something maintains changing state or enforces rules, it's probably its own class  
  - If it's just information attached to something else, it's probably just a field on another class  
  
    Applied to chess:  
    - `Color`, `GameStatus` are fixed sets of values, so they are enums.  
    - `Position` is just a (row, col) value with no behaviour, so it is a record.  
  - A square's color is derivable from its position, so it is not an entity.  
  - A piece's position is changing state that the board already knows, so it is not a field on `Piece`.  
    - `Piece` enforces the movement rules, so it is a class (with one subclass per piece type).  
  
- Define Relationships  
  - Which entity is the orchestrator: `Game`  
    - Which entities own the durable state: `Board` owns who stands where  
  - How do they depend on each other: `Piece.canMove` reads the `Board`; `Game` calls `Board`  
    - Specific logic lives in: movement in `Piece`, check/checkmate/stalemate in `Board`, turns and status in `Game`  
  
For Chess, whiteboard might show  
  
```  
Entities:  
- Game  
- Board  
- Player  
- Piece (abstract) -> King, Queen, Rook, Bishop, Knight, Pawn  
- Position (record)  
- Color (enum), GameStatus (enum)  
  
Relationships:  
- Game -> Board  
- Game -> Player (2x)  
- Board -> Piece (up to 32, in an 8x8 grid)  
- Piece -> Board (read-only, to check paths and targets)  
```  
  
## 3. Class Design  
  
Entity  
- What does this class need to remember to enforce these requirements  
- What does this class need to do in terms of operations or queries  
  
- Deriving State from Requirements  
- Deriving Behaviour from Requirements  
  
```  
class Game:  
  - board: Board  - white: Player  - black: Player  - current: Player  - status: GameStatus (ACTIVE, CHECK, CHECKMATE, STALEMATE)  
  + makeMove(from, to) -> bool  + getCurrentPlayer() -> Player  + getStatus() -> GameStatus  + getBoard() -> Board  - updateStatus()  
class Board:  
  - board: Piece[8][8]       // null means an empty square  
  + getPiece(position) -> Piece?  + makeMove(player, from, to) -> bool  + isLegalMove(from, to) -> bool  + isInCheck(color) -> bool  + isCheckmate(color) -> bool  + isStalemate(color) -> bool  + print()  - findKing(color) -> Position  - hasLegalMove(color) -> bool  
abstract class Piece:  
  - color: Color  
  + getColor() -> Color  + canMove(board, from, to) -> bool    // abstract, one rule per subclass  # canLandOn(board, to) -> bool        // empty or opponent's piece  # isPathClear(board, from, to) -> bool  
class Player:  
  - color: Color  
record Position(i, j)  
enum Color { WHITE, BLACK }  
enum GameStatus { ACTIVE, CHECK, CHECKMATE, STALEMATE }  
```  
  
Move flow in `Game.makeMove(from, to)`:  
  
```  
1. Reject if the game is already CHECKMATE or STALEMATE  
2. Board.makeMove(current, from, to):  
     a. piece at from must exist     b. piece color must match the current player     c. isLegalMove(from, to):          - piece.canMove(board, from, to)          - try the move, reject if own king is in check, then restore     d. move the piece (overwriting the destination is the capture)3. Switch the current player  
3. updateStatus(): CHECKMATE -> STALEMATE -> CHECK -> ACTIVE (for the player about to move)  
```  
  
### 4. Verification  
  
- Fool's mate: `f2-f3, e7-e5, g2-g4, d8-h4` ends in `CHECKMATE` for white.  
- Starting position is not checkmate, stalemate or check for either side.  
- A move after checkmate is rejected.  
- Rejected moves: moving from an empty square, moving the opponent's piece, moving out of turn, moving through a piece (Rook, Bishop, Queen), capturing your own piece, a pawn moving diagonally onto an empty square, a pawn moving straight onto an occupied square.  
- A move that exposes your own king (a pinned piece) is rejected.  
- Stalemate position: king boxed in with no check and no other moves gives `STALEMATE`.  
  
### 5. Extensibility  
  
- Castling  
  - Needs `hasMoved` state on King and Rook, and a check that the king does not pass through an attacked square.  
- En passant  
  - Needs the last move (a `Move` record: from, to, piece, captured) kept on `Game` or `Board`.  
- Promotion  
  - A pawn reaching the last row is replaced with a Queen (or a chosen piece) in `Game.makeMove`.  
- Undo/redo and move history  
  - Store `Move(from, to, piece, captured)` in a list. The captured piece is already read during the king-safety simulation.  
- Draw rules  
  - Fifty-move rule, threefold repetition, insufficient material: counters and position hashes on `Game`.  
- Resignation / draw offer  
  - Extra `GameStatus` values and methods on `Game`.  
- Different movement rules (variants)  
  - Pull the movement logic into a `MoveRule` strategy so pieces share sliding rules instead of repeating them.  
- Performance  
    - `hasLegalMove` tries every piece against every square. Generating only the squares each piece can reach would cut this down.