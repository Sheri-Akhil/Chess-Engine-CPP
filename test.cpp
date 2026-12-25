#include <iostream>
#include <cassert>
#include "Board.h"
#include "pawn.h"
#include "rook.h"
#include "knight.h"
#include "bishop.h"
#include "queen.h"
#include "king.h"

using namespace std;


// ==========================================
// TEST 1: INITIAL BOARD PLACEMENT
// ==========================================

void test_initial_board(){

    Board board;

    board.place(new king(piececolor::WHITE, position(7,4)), position(7,4));
    board.place(new king(piececolor::BLACK, position(0,4)), position(0,4));

    board.place(new pawn(piececolor::WHITE, position(6,4)), position(6,4));
    board.place(new pawn(piececolor::BLACK, position(1,4)), position(1,4));

    assert(board.get(position(7,4)) != nullptr);
    assert(board.get(position(0,4)) != nullptr);
    assert(board.get(position(6,4)) != nullptr);
    assert(board.get(position(1,4)) != nullptr);

    cout << "Test 1 Passed: Initial board placement\n";
}


// ==========================================
// TEST 2: PAWN MOVEMENT
// ==========================================

void test_pawn_movement(){

    Board board;

    board.place(new king(piececolor::WHITE, position(7,4)), position(7,4));
    board.place(new king(piececolor::BLACK, position(0,4)), position(0,4));

    board.place(new pawn(piececolor::WHITE, position(6,4)), position(6,4));

    assert(board.is_legal(position(6,4), position(4,4)));
    assert(board.is_legal(position(6,4), position(5,4)));

    assert(!board.is_legal(position(6,4), position(7,4)));
    assert(!board.is_legal(position(6,4), position(6,5)));

    cout << "Test 2 Passed: Pawn movement\n";
}


// ==========================================
// TEST 3: ROOK MOVEMENT
// ==========================================

void test_rook_movement(){

    Board board;

    board.place(new king(piececolor::WHITE, position(7,4)), position(7,4));
    board.place(new king(piececolor::BLACK, position(0,4)), position(0,4));

    board.place(new rook(piececolor::WHITE, position(4,0)), position(4,0));

    assert(board.is_legal(position(4,0), position(4,3)));
    assert(board.is_legal(position(4,0), position(1,0)));

    assert(!board.is_legal(position(4,0), position(2,2)));

    board.place(new pawn(piececolor::WHITE, position(4,2)), position(4,2));

    assert(!board.is_legal(position(4,0), position(4,3)));

    cout << "Test 3 Passed: Rook movement\n";
}


// ==========================================
// TEST 4: KNIGHT MOVEMENT
// ==========================================

void test_knight_movement(){

    Board board;

    board.place(new king(piececolor::WHITE, position(7,4)), position(7,4));
    board.place(new king(piececolor::BLACK, position(0,4)), position(0,4));

    board.place(new knight(piececolor::WHITE, position(4,4)), position(4,4));

    assert(board.is_legal(position(4,4), position(2,3)));
    assert(board.is_legal(position(4,4), position(3,2)));

    assert(!board.is_legal(position(4,4), position(2,2)));

    cout << "Test 4 Passed: Knight movement\n";
}


// ==========================================
// TEST 5: KING SAFETY
// ==========================================

void test_king_safety(){

    Board board;

    board.place(new king(piececolor::WHITE, position(7,4)), position(7,4));
    board.place(new king(piececolor::BLACK, position(0,0)), position(0,0));

    board.place(new rook(piececolor::BLACK, position(0,5)), position(0,5));

    assert(!board.is_legal(position(7,4), position(7,5)));

    cout << "Test 5 Passed: King safety\n";
}


// ==========================================
// TEST 6: CASTLING
// ==========================================

void test_castling(){

    Board board;

    board.place(new king(piececolor::WHITE, position(7,4)), position(7,4));
    board.place(new rook(piececolor::WHITE, position(7,7)), position(7,7));

    board.place(new king(piececolor::BLACK, position(0,0)), position(0,0));

    assert(board.can_castle(piececolor::WHITE, true));

    board.movePiece(position(7,4), position(7,6));

    assert(board.get(position(7,6))->get_type() == piecetype::KING);
    assert(board.get(position(7,5))->get_type() == piecetype::ROOK);

    cout << "Test 6 Passed: Castling\n";
}


// ==========================================
// TEST 7: EN PASSANT
// ==========================================

void test_enpassant(){

    Board board;

    board.place(new king(piececolor::WHITE, position(7,4)), position(7,4));
    board.place(new king(piececolor::BLACK, position(0,4)), position(0,4));

    board.place(new pawn(piececolor::WHITE, position(3,4)), position(3,4));
    board.place(new pawn(piececolor::BLACK, position(3,3)), position(3,3));

    position start(3,4);
    position end(2,3);
    position captured(3,3);

    assert(board.is_legal_enpassant(start,end,captured));

    board.move_en_passant(start,end,captured);

    assert(board.get(position(2,3)) != nullptr);
    assert(board.get(position(2,3))->get_color() == piececolor::WHITE);

    assert(board.get(position(3,3)) == nullptr);

    cout << "Test 7 Passed: En passant\n";
}


// ==========================================
// TEST 8: PAWN CAPTURE
// ==========================================

void test_pawn_capture(){

    Board board;

    board.place(new king(piececolor::WHITE, position(7,4)), position(7,4));
    board.place(new king(piececolor::BLACK, position(0,4)), position(0,4));

    board.place(new pawn(piececolor::WHITE, position(4,4)), position(4,4));
    board.place(new pawn(piececolor::BLACK, position(3,3)), position(3,3));

    // Pawn can capture diagonally
    assert(board.is_legal(position(4,4), position(3,3)));

    // Execute capture
    board.movePiece(position(4,4), position(3,3));

    assert(board.get(position(3,3)) != nullptr);
    assert(board.get(position(3,3))->get_color() == piececolor::WHITE);

    // Test diagonal movement into an empty square
    assert(!board.is_legal(position(3,3), position(2,2)));

    cout << "Test 8 Passed: Pawn capture\n";
}


// ==========================================
// TEST 9: EN PASSANT KING SAFETY
// ==========================================

void test_enpassant_king_safety(){

    Board board;

    // White king on e5
    board.place(new king(piececolor::WHITE, position(3,4)), position(3,4));

    // Black king
    board.place(new king(piececolor::BLACK, position(0,0)), position(0,0));

    // White pawn on f5
    board.place(new pawn(piececolor::WHITE, position(3,5)), position(3,5));

    // Black pawn on g5
    board.place(new pawn(piececolor::BLACK, position(3,6)), position(3,6));

    // Black rook on h5
    board.place(new rook(piececolor::BLACK, position(3,7)), position(3,7));

    // En passant would expose the white king to the rook
    assert(!board.is_legal_enpassant(
        position(3,5),
        position(2,6),
        position(3,6)
    ));

    cout << "Test 9 Passed: En passant king safety\n";
}


// ==========================================
// TEST 10: CASTLING THROUGH CHECK
// ==========================================

void test_castling_through_check(){

    Board board;

    board.place(new king(piececolor::WHITE, position(7,4)), position(7,4));
    board.place(new rook(piececolor::WHITE, position(7,7)), position(7,7));

    board.place(new king(piececolor::BLACK, position(0,0)), position(0,0));

    // Black rook attacks f1
    board.place(new rook(piececolor::BLACK, position(0,5)), position(0,5));

    assert(!board.can_castle(piececolor::WHITE, true));

    cout << "Test 10 Passed: Castling through check\n";
}


// ==========================================
// TEST 11: CASTLING AFTER ROOK MOVES
// ==========================================

void test_castling_after_rook_moves(){

    Board board;

    board.place(new king(piececolor::WHITE, position(7,4)), position(7,4));
    board.place(new rook(piececolor::WHITE, position(7,7)), position(7,7));

    board.place(new king(piececolor::BLACK, position(0,0)), position(0,0));

    // Move rook away and bring it back
    board.movePiece(position(7,7), position(6,7));
    board.movePiece(position(6,7), position(7,7));

    assert(!board.can_castle(piececolor::WHITE, true));

    cout << "Test 11 Passed: Castling after rook moves\n";
}


// ==========================================
// TEST 12: CASTLING AFTER KING MOVES
// ==========================================

void test_castling_after_king_moves(){

    Board board;

    board.place(new king(piececolor::WHITE, position(7,4)), position(7,4));
    board.place(new rook(piececolor::WHITE, position(7,7)), position(7,7));

    board.place(new king(piececolor::BLACK, position(0,0)), position(0,0));

    // Move king away and bring it back
    board.movePiece(position(7,4), position(6,4));
    board.movePiece(position(6,4), position(7,4));

    assert(!board.can_castle(piececolor::WHITE, true));

    cout << "Test 12 Passed: Castling after king moves\n";
}


// ==========================================
// TEST 13: CHECKMATE
// ==========================================

void test_checkmate(){

    Board board;

    board.place(new king(piececolor::BLACK, position(0,0)), position(0,0));
    board.place(new king(piececolor::WHITE, position(2,2)), position(2,2));
    board.place(new queen(piececolor::WHITE, position(1,1)), position(1,1));

    assert(board.is_checkmate(piececolor::BLACK));

    cout << "Test 13 Passed: Checkmate\n";
}


// ==========================================
// TEST 14: STALEMATE
// ==========================================

void test_stalemate(){

    Board board;

    board.place(new king(piececolor::BLACK, position(0,0)), position(0,0));
    board.place(new king(piececolor::WHITE, position(2,2)), position(2,2));
    board.place(new queen(piececolor::WHITE, position(1,2)), position(1,2));

    assert(board.is_stalemate(piececolor::BLACK));

    cout << "Test 14 Passed: Stalemate\n";
}


// ==========================================
// TEST 15: KING CANNOT BE CAPTURED
// ==========================================

void test_king_capture(){

    Board board;

    board.place(new king(piececolor::WHITE, position(7,7)), position(7,7));
    board.place(new king(piececolor::BLACK, position(0,0)), position(0,0));

    board.place(new rook(piececolor::WHITE, position(7,0)), position(7,0));

    assert(!board.is_legal(position(7,0), position(0,0)));

    cout << "Test 15 Passed: King cannot be captured\n";
}


// ==========================================
// MAIN TEST RUNNER
// ==========================================

int main(){

    cout << "\n========== CHESS ENGINE TESTING ==========\n\n";

    test_initial_board();
    test_pawn_movement();
    test_rook_movement();
    test_knight_movement();
    test_king_safety();
    test_castling();
    test_enpassant();

    test_pawn_capture();
    test_enpassant_king_safety();
    test_castling_through_check();
    test_castling_after_rook_moves();
    test_castling_after_king_moves();
    test_checkmate();
    test_stalemate();
    test_king_capture();

    cout << "\n========== ALL TESTS PASSED ==========\n";

    return 0;
}
