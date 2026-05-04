

/*
 * PROJECT: Gomoku AI Engine 42
 * AUTHOR: [Yusuf Esenek]
 * This project is licensed under the MIT License.
 *  DESCRIPTION:
 * A competitive Gomoku (Five in a Row) AI implemented in C++.
 * It uses the Alpha-Beta Pruning algorithm and a custom heuristic evaluation
 * function to calculate the best moves on a 19x19 board.
 * * COMPILATION:
 * For best performance, use the -O3 optimization flag:
 * g++ -O3 main.cpp -o gomoku
 * * USAGE:
 * ./gomoku
 * Enter moves in notation format (e.g., "h10", "j5").
 */


#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>


using namespace std;

constexpr int SIZE = 19;


enum Color {

    EMPTY = 0,

    BLACK = 1,

    WHITE = 2

};


struct Stone {

    int row;

    int col;

    Color color;



    int idx() const {

        return row * SIZE + col;

    }


    void move_inplace ( int dr, int dc ) {

        row += dr;

        col += dc;

    }

    Stone move_temp ( int dr, int dc ) const {

        return {row + dr, col + dc, color};

    }

};


class Board {

public:


    Color grid[SIZE * SIZE];

    struct Coord {

        int row;

        int col;

    };

    Board() {

        for ( int i = 0; i < SIZE * SIZE; i++ )

            grid[i] = EMPTY;

    }


    inline bool in_bounds ( int r, int c ) const noexcept {
        return ( static_cast<unsigned int> ( r ) < SIZE ) && ( static_cast<unsigned int> ( c ) < SIZE );
    }


    inline Color get ( int r, int c ) const {

        if ( in_bounds ( r,c ) ) {

            return grid[r * SIZE + c];

        }

        return EMPTY;

    }

    Coord get_coord ( int idx ) const {

        return { idx / SIZE, idx % SIZE };

    }


    void set ( int r, int c, Color color ) {

        if ( in_bounds ( r,c ) ) {

            grid[r * SIZE + c] = color;

        }

    }

    struct TempMove {

        Board& board;

        int row, col;

        Color old_color;


        TempMove ( Board& b, int r, int c, Color new_color )

            : board ( b ), row ( r ), col ( c ), old_color ( b.get ( r, c ) ) {

            board.set ( r, c, new_color );

        }


        ~TempMove() {

            board.set ( row, col, old_color );

        }

    };


};


Color opposite ( Color c ) {

    if ( c == BLACK ) return WHITE;

    if ( c == WHITE ) return BLACK;

    return EMPTY;

}


int count_one_way ( const Board& b, Stone s, int dr, int dc ) {

    int count = 0;

    Stone current = s.move_temp ( dr, dc );


    while ( b.in_bounds ( current.row, current.col ) &&

            b.get ( current.row, current.col ) == s.color ) {

        count++;

        current.move_inplace ( dr, dc );

    }

    return count;

}


int eval_patterns ( Board& b, Stone& s ) {

    Color color = s.color;


    int dirs[4][2] = {{0,1},{1,0},{1,1},{1,-1}};

    int total_score = 0;


    for ( auto& d : dirs ) {

        int dr = d[0];

        int dc = d[1];


        int forward = count_one_way ( b, s, dr, dc );

        int backward = count_one_way ( b, s, -dr, -dc );

        int total = 1 + forward + backward;


        if ( total >= 5 ) {

            total_score += 1000000;

            continue;

        }


        int fr = s.row + dr * ( forward + 1 );

        int fc = s.col + dc * ( forward + 1 );

        int br = s.row - dr * ( backward + 1 );

        int bc = s.col - dc * ( backward + 1 );


        bool f_blocked = !b.in_bounds ( fr, fc ) || b.get ( fr, fc ) != EMPTY;

        bool b_blocked = !b.in_bounds ( br, bc ) || b.get ( br, bc ) != EMPTY;


        if ( total < 2 ) continue;


        // ---------- FOUR ----------

        if ( total == 4 ) {

            if ( !f_blocked && !b_blocked ) {

                total_score += 500000;

            } else if ( f_blocked ^ b_blocked ) {

                total_score += 40000;

            } else {

                total_score += 500;

            }

            continue;

        }


        // ---------- SEMI BLOCKED ----------

        if ( f_blocked ^ b_blocked ) {

            if ( total == 2 ) total_score += 200;

            else if ( total == 3 ) total_score += 800;

        }


        // ---------- OPEN BOTH SIDES ----------

        else if ( !f_blocked && !b_blocked ) {


            // ===== FORWARD =====

            int f1_r = s.row + dr * ( forward + 1 );

            int f1_c = s.col + dc * ( forward + 1 );


            int f2_r = s.row + dr * ( forward + 2 );

            int f2_c = s.col + dc * ( forward + 2 );


            int f3_r = s.row + dr * ( forward + 3 );

            int f3_c = s.col + dc * ( forward + 3 );


            int f4_r = s.row + dr * ( forward + 4 );

            int f4_c = s.col + dc * ( forward + 4 );


            // ===== BACKWARD =====

            int b1_r = s.row - dr * ( backward + 1 );

            int b1_c = s.col - dc * ( backward + 1 );


            int b2_r = s.row - dr * ( backward + 2 );

            int b2_c = s.col - dc * ( backward + 2 );


            int b3_r = s.row - dr * ( backward + 3 );

            int b3_c = s.col - dc * ( backward + 3 );


            int b4_r = s.row - dr * ( backward + 4 );

            int b4_c = s.col - dc * ( backward + 4 );


            // ===== CHECKS =====

            bool f1_empty = b.in_bounds ( f1_r,f1_c ) && b.get ( f1_r,f1_c ) == EMPTY;

            bool f2_empty = b.in_bounds ( f2_r,f2_c ) && b.get ( f2_r,f2_c ) == EMPTY;

            bool f2_color = b.in_bounds ( f2_r,f2_c ) && b.get ( f2_r,f2_c ) == color;

            bool f3_empty = b.in_bounds ( f3_r,f3_c ) && b.get ( f3_r,f3_c ) == EMPTY;

            bool f3_color = b.in_bounds ( f3_r,f3_c ) && b.get ( f3_r,f3_c ) == color;


            bool b1_empty = b.in_bounds ( b1_r,b1_c ) && b.get ( b1_r,b1_c ) == EMPTY;

            bool b2_empty = b.in_bounds ( b2_r,b2_c ) && b.get ( b2_r,b2_c ) == EMPTY;

            bool b2_color = b.in_bounds ( b2_r,b2_c ) && b.get ( b2_r,b2_c ) == color;

            bool b3_empty = b.in_bounds ( b3_r,b3_c ) && b.get ( b3_r,b3_c ) == EMPTY;

            bool b3_color = b.in_bounds ( b3_r,b3_c ) && b.get ( b3_r,b3_c ) == color;


            // ===== MERGED =====

            bool g_ok = f2_empty || b2_empty;

            bool h_ok = f3_color || b3_color;

            bool j_ok =

                ( b.in_bounds ( f4_r,f4_c ) && b.get ( f4_r,f4_c ) == color ) ||

                ( b.in_bounds ( b4_r,b4_c ) && b.get ( b4_r,b4_c ) == color );


            bool back_empty = f1_empty || b1_empty;

            bool gap = back_empty;

            bool far_empty = f3_empty || b3_empty;


            // ---------- TOTAL == 2 ----------

            if ( total == 2 ) {

                if ( g_ok && h_ok && j_ok ) {

                    total_score += 50000;

                } else if ( g_ok && h_ok ) {

                    total_score += 1650;

                } else if ( g_ok && back_empty ) {

                    total_score += 300;

                } else if ( g_ok ) {

                    total_score += 150;

                }

            }


            // ---------- TOTAL == 3 ----------

            else if ( total == 3 ) {


                if ( g_ok && back_empty && h_ok ) {

                    total_score += 15000;

                } else if ( g_ok && back_empty ) {

                    total_score += 8000;

                } else if ( g_ok && h_ok ) {

                    total_score += 7000;

                } else if ( gap && h_ok ) {

                    total_score += 2500;

                } else if ( gap && far_empty ) {

                    total_score += 1800;

                } else if ( h_ok && back_empty ) {

                    total_score += 3000;

                } else if ( !g_ok && !back_empty ) {

                    total_score -= 500;

                } else {

                    total_score += 500;

                }

            }

        }

    }

    return total_score;

}

inline bool has_neighbor ( const Board& b, int r, int c, int dist = 2 ) {
    for ( int dr = -dist; dr <= dist; dr++ ) {
        for ( int dc = -dist; dc <= dist; dc++ ) {
            if ( dr == 0 && dc == 0 ) continue;

            int nr = r + dr;
            int nc = c + dc;

            if ( b.in_bounds ( nr, nc ) && b.get ( nr, nc ) != EMPTY )
                return true;
        }
    }
    return false;
}

inline bool is_win ( Board& b, int r, int c, Color color ) {

    int dirs[4][2] = {{0,1},{1,0},{1,1},{1,-1}};

    for ( auto& d : dirs ) {
        int dr = d[0], dc = d[1];

        int count = 1;

        // ileri
        for ( int k = 1; k < 5; k++ ) {
            int nr = r + dr*k;
            int nc = c + dc*k;
            if ( !b.in_bounds ( nr,nc ) || b.get ( nr,nc ) != color ) break;
            count++;
        }

        // geri
        for ( int k = 1; k < 5; k++ ) {
            int nr = r - dr*k;
            int nc = c - dc*k;
            if ( !b.in_bounds ( nr,nc ) || b.get ( nr,nc ) != color ) break;
            count++;
        }

        if ( count >= 5 ) return true;
    }

    return false;
}

inline int prediction ( Board& b, Color player, int depth, int alpha, int beta, int last_r, int last_c ) {

    if ( depth == 0 ) {

        if ( last_r == -1 ) return 0;

        Color c = b.get ( last_r, last_c );
        if ( c == EMPTY ) return 0;

        Stone s{last_r, last_c, c};
        int val = eval_patterns ( b, s );

        Stone opp{last_r, last_c, opposite ( c ) };
        int danger = eval_patterns ( b, opp );

        int score = val - danger;

        return ( c == player ) ? score : -score;
    }

    bool hasMove = false;

    for ( int i = 0; i < SIZE; i++ ) {
        for ( int j = 0; j < SIZE; j++ ) {

            if ( b.get ( i,j ) != EMPTY || !has_neighbor ( b, i, j, 2 ) )
                continue;

            hasMove = true;

            Board::TempMove tmp ( b, i, j, player );

            if ( is_win ( b, i, j, player ) ) {
                return 10000000 - depth;
            }

            int score = -prediction (
                            b,
                            opposite ( player ),
                            depth - 1,
                            -beta,
                            -alpha,
                            i,
                            j
                        );

            if ( score > alpha )
                alpha = score;

            if ( alpha >= beta )
                return alpha;
        }
    }

    if ( !hasMove )
        return 0;

    return alpha;
}



pair<int, int> find_best_move ( Board& b, Color ai, int depth ) {
    int best_val = -20000000;
    pair<int, int> best_move = {-1, -1};


    int alpha = -20000000;
    int beta = 20000000;

    // 1. Önce tahtayı tara
    for ( int i = 0; i < SIZE; i++ ) {
        for ( int j = 0; j < SIZE; j++ ) {
            if ( b.get ( i, j ) != EMPTY || !has_neighbor ( b, i, j, 2 ) )
                continue;

            Board::TempMove tmp ( b, i, j, ai );

            if ( is_win ( b, i, j, ai ) ) {
                return {i, j};
            }

            int move_val = -prediction ( b, opposite ( ai ), depth - 1, -beta, -alpha, i, j );

            // 4. En iyiyi güncelle
            if ( move_val > best_val ) {
                best_val = move_val;
                best_move = {i, j};
            }

            if ( move_val > alpha ) {
                alpha = move_val;
            }
        }
    }

    if ( best_move.first == -1 ) {
        return {SIZE / 2, SIZE / 2};
    }

    return best_move;
}



void print_board ( const Board& b ) {
    cout << "\n   ";
    for ( int c = 0; c < SIZE; c++ ) {
        cout << ( char ) ( 'a' + c ) << " ";
    }
    cout << "\n";

    for ( int r = 0; r < SIZE; r++ ) {
        if ( r + 1 < 10 ) cout << " ";
        cout << r + 1 << " ";
        for ( int c = 0; c < SIZE; c++ ) {
            Color col = b.get ( r, c );
            if ( col == EMPTY ) cout << ". ";
            else if ( col == BLACK ) cout << "X ";
            else if ( col == WHITE ) cout << "O ";
        }
        cout << r + 1 << "\n";
    }

    cout << "   ";
    for ( int c = 0; c < SIZE; c++ ) {
        cout << ( char ) ( 'a' + c ) << " ";
    }
    cout << "\n\n";
}

int main() {
    Board gameBoard;
    cout << "=== GOMOKU AI ===" << endl;
    cout << "Example move: c5, h10 etc." << endl;

    int depth = 4;

    while ( true ) {
        print_board ( gameBoard );
        string input;
        int r = -1, c = -1;

        while ( true ) {
            cout << "Type your move: ";
            cin >> input;

            if ( input.length() >= 2 ) {
                char col_char = tolower ( input[0] );
                c = col_char - 'a';

                try {
                    r = stoi ( input.substr ( 1 ) ) - 1;

                    if ( r >= 0 && r < SIZE && c >= 0 && c < SIZE && gameBoard.get ( r, c ) == EMPTY ) {
                        break;
                    }
                } catch ( ... ) {
                }
            }
            cout << "Invalid move\n";
        }

        gameBoard.set ( r, c, BLACK );

        if ( is_win ( gameBoard, r, c, BLACK ) ) {
            print_board ( gameBoard );
            cout << "You won\n";
            break;
        }

        print_board ( gameBoard );
        cout << "AI thinking...\n";

        pair<int, int> ai_move = find_best_move ( gameBoard, WHITE, depth );
        gameBoard.set ( ai_move.first, ai_move.second, WHITE );

        cout << "AI Hmove: " << ( char ) ( 'a' + ai_move.second ) << ai_move.first + 1 << "\n";
        if ( is_win ( gameBoard, ai_move.first, ai_move.second, WHITE ) ) {
            print_board ( gameBoard );
            cout << "AI won\n";
            break;
        }
    }

    return 0;
}
