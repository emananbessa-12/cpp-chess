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
    
    // Basic move function (without validation for now)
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
        
        // Make the move (validation coming in next step)
        board[toRow][toCol] = movingPiece;
        board[fromRow][fromCol] = Piece();
        
        // Switch players
        currentPlayer = (currentPlayer == WHITE) ? BLACK : WHITE;
        
        return true;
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
    cout << "Welcome to Chess!" << endl;
    cout << "Use algebraic notation: a1-h8" << endl;
    cout << "White pieces: PRNBQK, Black pieces: prnbqk" << endl << endl;
    
    ChessBoard game;
    game.play();
    
    return 0;
}