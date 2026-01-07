#include <iostream>
#include <vector>
#include <string>
#include <cctype>
using namespace std;

enum PieceType { EMPTY = 0, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING };
enum Color { NONE = 0, WHITE, BLACK };

struct Piece {
    PieceType type;
    Color color;

    Piece() : type(EMPTY), color(NONE) {}
    Piece(PieceType t, Color c) : type(t), color(c) {}

    // Display piece with proper symbols
    char getSymbol() const {
        if (type == EMPTY) return '.';

        char symbols[] = {' ', 'P', 'R', 'N', 'B', 'Q', 'K'};
        char symbol = symbols[type];

        // Lowercase for black pieces, uppercase for white
        return (color == BLACK) ? tolower(symbol) : symbol;
    }

    bool isEmpty() const { return type == EMPTY; }
};

class ChessBoard {
private:
    vector<vector<Piece> > board;
    Color currentPlayer;
    
public:
    ChessBoard() : currentPlayer(WHITE) {
        board.resize(8, vector<Piece>(8));
        setupInitialPosition();
    }
    
    void setupInitialPosition() {
        // Clear board
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                board[i][j] = Piece();
            }
        }
        
        // Setup white pieces (bottom rows)
        board[7][0] = Piece(ROOK, WHITE);   board[7][7] = Piece(ROOK, WHITE);
        board[7][1] = Piece(KNIGHT, WHITE); board[7][6] = Piece(KNIGHT, WHITE);
        board[7][2] = Piece(BISHOP, WHITE); board[7][5] = Piece(BISHOP, WHITE);
        board[7][3] = Piece(QUEEN, WHITE);  board[7][4] = Piece(KING, WHITE);
        
        // White pawns
        for (int j = 0; j < 8; j++) {
            board[6][j] = Piece(PAWN, WHITE);
        }
        
        // Setup black pieces (top rows)
        board[0][0] = Piece(ROOK, BLACK);   board[0][7] = Piece(ROOK, BLACK);
        board[0][1] = Piece(KNIGHT, BLACK); board[0][6] = Piece(KNIGHT, BLACK);
        board[0][2] = Piece(BISHOP, BLACK); board[0][5] = Piece(BISHOP, BLACK);
        board[0][3] = Piece(QUEEN, BLACK);  board[0][4] = Piece(KING, BLACK);
        
        // Black pawns
        for (int j = 0; j < 8; j++) {
            board[1][j] = Piece(PAWN, BLACK);
        }
    }
    
    void display() const {
        system("clear");
        cout << "=== CHESS GAME ===" << endl;
        cout << "Current player: " << (currentPlayer == WHITE ? "White" : "Black") << endl << endl;
        
        cout << "  a b c d e f g h" << endl;
        for (int i = 0; i < 8; i++) {
            cout << (8 - i) << " ";
            for (int j = 0; j < 8; j++) {
                cout << board[i][j].getSymbol() << " ";
            }
            cout << (8 - i) << endl;
        }
        cout << "  a b c d e f g h" << endl << endl;
    }
    
    // Convert chess notation (e.g., "e2") to array indices
    pair<int, int> notationToIndices(const string& notation) const {
        if (notation.length() != 2) return make_pair(-1, -1);
        
        int col = notation[0] - 'a';  // a=0, b=1, ..., h=7
        int row = 8 - (notation[1] - '0');  // 8=0, 7=1, ..., 1=7
        
        if (row < 0 || row > 7 || col < 0 || col > 7) {
            return make_pair(-1, -1);
        }
        
        return make_pair(row, col);
    }
    
    // Get piece at specific position
    Piece getPiece(int row, int col) const {
        if (row < 0 || row > 7 || col < 0 || col > 7) {
            return Piece(); // Return empty piece for invalid positions
        }
        return board[row][col];
    }
    
    // Check if a square is under attack by the opposing color
    bool isSquareAttacked(int row, int col, Color attackingColor) const {
        // Check all pieces of the attacking color to see if they can attack this square
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                Piece piece = board[i][j];
                if (piece.color == attackingColor && !piece.isEmpty()) {
                    if (isValidMoveIgnoringCheck(i, j, row, col)) {
                        return true;
                    }
                }
            }
        }
        return false;
    }
    
    // Validate pawn moves (most complex piece due to special rules)
    bool isValidPawnMove(int fromRow, int fromCol, int toRow, int toCol) const {
        Piece pawn = board[fromRow][fromCol];
        int direction = (pawn.color == WHITE) ? -1 : 1;  // White moves up (-), Black moves down (+)
        int startRow = (pawn.color == WHITE) ? 6 : 1;
        
        // Forward move (1 or 2 squares)
        if (fromCol == toCol) {
            // One square forward
            if (toRow == fromRow + direction && board[toRow][toCol].isEmpty()) {
                return true;
            }
            // Two squares forward from starting position
            if (fromRow == startRow && toRow == fromRow + 2 * direction && 
                board[toRow][toCol].isEmpty() && board[fromRow + direction][fromCol].isEmpty()) {
                return true;
            }
        }
        // Diagonal capture
        else if (abs(fromCol - toCol) == 1 && toRow == fromRow + direction) {
            if (!board[toRow][toCol].isEmpty() && board[toRow][toCol].color != pawn.color) {
                return true;
            }
        }
        
        return false;
    }
    
    // Validate rook moves (horizontal and vertical lines)
    bool isValidRookMove(int fromRow, int fromCol, int toRow, int toCol) const {
        // Must move in straight line (same row or same column)
        if (fromRow != toRow && fromCol != toCol) return false;
        
        // Check if path is clear
        int rowStep = (toRow > fromRow) ? 1 : (toRow < fromRow) ? -1 : 0;
        int colStep = (toCol > fromCol) ? 1 : (toCol < fromCol) ? -1 : 0;
        
        int currentRow = fromRow + rowStep;
        int currentCol = fromCol + colStep;
        
        while (currentRow != toRow || currentCol != toCol) {
            if (!board[currentRow][currentCol].isEmpty()) return false;
            currentRow += rowStep;
            currentCol += colStep;
        }
        
        return true;
    }
    
    // Validate knight moves (L-shaped: 2+1 or 1+2)
    bool isValidKnightMove(int fromRow, int fromCol, int toRow, int toCol) const {
        int rowDiff = abs(toRow - fromRow);
        int colDiff = abs(toCol - fromCol);
        
        // Knight moves in L-shape: (2,1) or (1,2)
        return (rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2);
    }
    
    // Validate bishop moves (diagonal lines)
    bool isValidBishopMove(int fromRow, int fromCol, int toRow, int toCol) const {
        // Must move diagonally (same distance horizontally and vertically)
        if (abs(toRow - fromRow) != abs(toCol - fromCol)) return false;
        
        // Check if diagonal path is clear
        int rowStep = (toRow > fromRow) ? 1 : -1;
        int colStep = (toCol > fromCol) ? 1 : -1;
        
        int currentRow = fromRow + rowStep;
        int currentCol = fromCol + colStep;
        
        while (currentRow != toRow && currentCol != toCol) {
            if (!board[currentRow][currentCol].isEmpty()) return false;
            currentRow += rowStep;
            currentCol += colStep;
        }
        
        return true;
    }
    
    // Validate queen moves (combines rook + bishop)
    bool isValidQueenMove(int fromRow, int fromCol, int toRow, int toCol) const {
        return isValidRookMove(fromRow, fromCol, toRow, toCol) || 
               isValidBishopMove(fromRow, fromCol, toRow, toCol);
    }
    
    // Validate king moves (one square in any direction)
    bool isValidKingMove(int fromRow, int fromCol, int toRow, int toCol) const {
        int rowDiff = abs(toRow - fromRow);
        int colDiff = abs(toCol - fromCol);
        
        // King moves one square in any direction
        return rowDiff <= 1 && colDiff <= 1 && (rowDiff != 0 || colDiff != 0);
    }
    
    // Master move validation function (ignoring check for now)
    bool isValidMoveIgnoringCheck(int fromRow, int fromCol, int toRow, int toCol) const {
        Piece movingPiece = board[fromRow][fromCol];
        Piece targetPiece = board[toRow][toCol];
        
        // Can't capture your own pieces
        if (!targetPiece.isEmpty() && targetPiece.color == movingPiece.color) {
            return false;
        }
        
        // Validate move based on piece type
        switch (movingPiece.type) {
            case PAWN:   return isValidPawnMove(fromRow, fromCol, toRow, toCol);
            case ROOK:   return isValidRookMove(fromRow, fromCol, toRow, toCol);
            case KNIGHT: return isValidKnightMove(fromRow, fromCol, toRow, toCol);
            case BISHOP: return isValidBishopMove(fromRow, fromCol, toRow, toCol);
            case QUEEN:  return isValidQueenMove(fromRow, fromCol, toRow, toCol);
            case KING:   return isValidKingMove(fromRow, fromCol, toRow, toCol);
            default:     return false;
        }
    }
    
    // Find king position for check detection
    pair<int, int> findKing(Color color) const {
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                Piece piece = board[i][j];
                if (piece.type == KING && piece.color == color) {
                    return make_pair(i, j);
                }
            }
        }
        return make_pair(-1, -1);  // Should never happen in valid game
    }
    
    // Check if the current player's king is in check
    bool isInCheck(Color color) const {
        pair<int, int> kingPos = findKing(color);
        if (kingPos.first == -1) return false;
        
        Color enemyColor = (color == WHITE) ? BLACK : WHITE;
        return isSquareAttacked(kingPos.first, kingPos.second, enemyColor);
    }
    
    // Complete move validation including check rules
    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol) const {
        // Basic move validation first
        if (!isValidMoveIgnoringCheck(fromRow, fromCol, toRow, toCol)) {
            return false;
        }
        
        // Simulate the move to check if it leaves king in check
        Piece movingPiece = board[fromRow][fromCol];
        Piece capturedPiece = board[toRow][toCol];
        
        // Make temporary move
        ChessBoard tempBoard = *this;
        tempBoard.board[toRow][toCol] = movingPiece;
        tempBoard.board[fromRow][fromCol] = Piece();
        
        // Check if this move leaves own king in check
        if (tempBoard.isInCheck(movingPiece.color)) {
            return false;
        }
        
        return true;
    }
    
    // Enhanced makeMove with full validation
    bool makeMove(const string& from, const string& to) {
        pair<int, int> fromPos = notationToIndices(from);
        pair<int, int> toPos = notationToIndices(to);
        
        if (fromPos.first == -1 || toPos.first == -1) {
            cout << "Invalid notation!" << endl;
            return false;
        }
        
        int fromRow = fromPos.first, fromCol = fromPos.second;
        int toRow = toPos.first, toCol = toPos.second;
        
        Piece movingPiece = board[fromRow][fromCol];
        
        // Basic checks
        if (movingPiece.isEmpty()) {
            cout << "No piece at " << from << "!" << endl;
            return false;
        }
        
        if (movingPiece.color != currentPlayer) {
            cout << "That's not your piece!" << endl;
            return false;
        }
        
        // Full move validation
        if (!isValidMove(fromRow, fromCol, toRow, toCol)) {
            cout << "Invalid move!" << endl;
            return false;
        }
        
        // Make the move
        board[toRow][toCol] = movingPiece;
        board[fromRow][fromCol] = Piece();
        
        // Check if opponent is now in check
        currentPlayer = (currentPlayer == WHITE) ? BLACK : WHITE;
        if (isInCheck(currentPlayer)) {
            cout << "Check!" << endl;
        }
        
        return true;
    }

    // Generate all possible moves for a piece at given position
    vector<pair<int, int>> getPossibleMoves(int fromRow, int fromCol) const {
        vector<pair<int, int>> moves;
        
        for (int toRow = 0; toRow < 8; toRow++) {
            for (int toCol = 0; toCol < 8; toCol++) {
                if (isValidMove(fromRow, fromCol, toRow, toCol)) {
                    moves.push_back(make_pair(toRow, toCol));
                }
            }
        }
        
        return moves;
    }
    
    // Get all possible moves for the current player
    vector<pair<pair<int, int>, pair<int, int>>> getAllPossibleMoves(Color color) const {
        vector<pair<pair<int, int>, pair<int, int>>> allMoves;
        
        for (int fromRow = 0; fromRow < 8; fromRow++) {
            for (int fromCol = 0; fromCol < 8; fromCol++) {
                Piece piece = board[fromRow][fromCol];
                
                if (piece.color == color && !piece.isEmpty()) {
                    vector<pair<int, int>> moves = getPossibleMoves(fromRow, fromCol);
                    
                    for (const auto& move : moves) {
                        allMoves.push_back(make_pair(make_pair(fromRow, fromCol), move));
                    }
                }
            }
        }
        
        return allMoves;
    }
    
    // Check if the current player is in checkmate
    bool isCheckmate(Color color) const {
        // Must be in check to be checkmate
        if (!isInCheck(color)) return false;
        
        // If there are any legal moves, it's not checkmate
        vector<pair<pair<int, int>, pair<int, int>>> moves = getAllPossibleMoves(color);
        return moves.empty();
    }
    
    // Check if the current player is in stalemate
    bool isStalemate(Color color) const {
        // Must NOT be in check to be stalemate
        if (isInCheck(color)) return false;
        
        // If there are no legal moves, it's stalemate
        vector<pair<pair<int, int>, pair<int, int>>> moves = getAllPossibleMoves(color);
        return moves.empty();
    }
    
    // Check if the game is over and determine result
    int checkGameStatus() const {
        if (isCheckmate(currentPlayer)) {
            return (currentPlayer == WHITE) ? 2 : 1;  // 1 = White wins, 2 = Black wins
        }
        if (isStalemate(currentPlayer)) {
            return 3;  // Draw by stalemate
        }
        return 0;  // Game continues
    }
    
    // Enhanced move function with game over detection
    bool makeMove(const string& from, const string& to) {
        pair<int, int> fromPos = notationToIndices(from);
        pair<int, int> toPos = notationToIndices(to);
        
        if (fromPos.first == -1 || toPos.first == -1) {
            cout << "Invalid notation! Use format like 'e2' or 'e4'" << endl;
            return false;
        }
        
        int fromRow = fromPos.first, fromCol = fromPos.second;
        int toRow = toPos.first, toCol = toPos.second;
        
        Piece movingPiece = board[fromRow][fromCol];
        
        // Basic checks
        if (movingPiece.isEmpty()) {
            cout << "No piece at " << from << "!" << endl;
            return false;
        }
        
        if (movingPiece.color != currentPlayer) {
            cout << "That's not your piece!" << endl;
            return false;
        }
        
        // Full move validation
        if (!isValidMove(fromRow, fromCol, toRow, toCol)) {
            cout << "Invalid move! " << from << " to " << to << " is not legal." << endl;
            return false;
        }
        
        // Show what piece was captured
        Piece capturedPiece = board[toRow][toCol];
        if (!capturedPiece.isEmpty()) {
            cout << "Captured " << capturedPiece.getSymbol() << "!" << endl;
        }
        
        // Make the move
        board[toRow][toCol] = movingPiece;
        board[fromRow][fromCol] = Piece();
        
        cout << "Move: " << from << " to " << to << endl;
        
        // Switch players
        currentPlayer = (currentPlayer == WHITE) ? BLACK : WHITE;
        
        // Check game status
        if (isInCheck(currentPlayer)) {
            cout << (currentPlayer == WHITE ? "White" : "Black") << " is in check!" << endl;
        }
        
        return true;
    }
    
    // Enhanced play function with game completion
    void play() {
        string from, to;
        
        while (true) {
            display();
            
            // Check for game over conditions
            int gameStatus = checkGameStatus();
            if (gameStatus != 0) {
                cout << "=== GAME OVER ===" << endl;
                if (gameStatus == 1) {
                    cout << "🏆 WHITE WINS BY CHECKMATE! 🏆" << endl;
                } else if (gameStatus == 2) {
                    cout << "🏆 BLACK WINS BY CHECKMATE! 🏆" << endl;
                } else if (gameStatus == 3) {
                    cout << "🤝 DRAW BY STALEMATE! 🤝" << endl;
                }
                break;
            }
            
            cout << (currentPlayer == WHITE ? "White" : "Black") << "'s turn." << endl;
            cout << "Enter move (e.g., 'e2 e4') or 'quit': ";
            cin >> from;
            
            if (from == "quit") {
                cout << "Thanks for playing!" << endl;
                break;
            }
            
            if (from == "help") {
                cout << "\n=== HELP ===" << endl;
                cout << "• Use chess notation: a1-h8" << endl;
                cout << "• White pieces: PRNBQK" << endl;
                cout << "• Black pieces: prnbqk" << endl;
                cout << "• Example moves: 'e2 e4', 'g1 f3'" << endl;
                cout << "• Type 'quit' to exit" << endl << endl;
                continue;
            }
            
            cin >> to;
            makeMove(from, to);
        }
    }
    
    void play() {
        string from, to;
        
        while (true) {
            display();
            
            cout << "Enter move (e.g., 'e2 e4') or 'quit': ";
            cin >> from;
            
            if (from == "quit") break;
            
            cin >> to;
            makeMove(from, to);
        }
    }
};

int main() {
    cout << "🏁 Welcome to Chess! 🏁" << endl;
    cout << "=====================================" << endl;
    cout << "Features: Full move validation, check/checkmate detection" << endl;
    cout << "Type 'help' during play for instructions" << endl;
    cout << "Use algebraic notation (e.g., 'e2 e4')" << endl << endl;
    
    ChessBoard game;
    game.play();
    
    cout << "\nThanks for playing this complete chess implementation!" << endl;
    return 0;
}