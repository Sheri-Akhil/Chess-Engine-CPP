#pragma once
#include "piece.h"
#include "Board.h"
#include <cmath>

class pawn : public piece{
    public:
        pawn(piececolor c,position p) : piece(c,piecetype::PAWN,p){}

        bool isValidMove(position p,Board &board){

            int end_row = p.row;
            int end_column = p.column;

            int curr_row = this->pos.row;
            int curr_column = this->pos.column;

            // Boundary check
            if(end_row < 0 || end_row > 7 || end_column < 0 || end_column > 7)
                return false;

            // Same position check
            if(curr_row == end_row && curr_column == end_column)
                return false;

            piececolor color = this->get_color();

            int direction = (color == piececolor::WHITE) ? -1 : 1;

            int starting_row = (color == piececolor::WHITE) ? 6 : 1;

            piece* target = board.get(p);

            int row_diff = end_row - curr_row;
            int col_diff = end_column - curr_column;

            // Straight movement
            if(col_diff == 0){

                // Cannot move forward if occupied
                if(target != nullptr)
                    return false;

                // One square forward
                if(row_diff == direction)
                    return true;

                // Two squares forward from starting position
                if(curr_row == starting_row && row_diff == 2 * direction){

                    position middle(curr_row + direction,curr_column);

                    if(board.get(middle) != nullptr)
                        return false;

                    return true;
                }

                return false;
            }

            // Diagonal capture
            if(abs(col_diff) == 1 && row_diff == direction){
                if(target != nullptr){
                    return color != target->get_color();
                }
            }

            return false;
        }

        bool can_attack(position p, Board &board) override{
            // pawn can attack only in diagonal path

            int end_row = p.row;
            int end_column = p.column;

            int curr_row = this->pos.row;
            int curr_column = this->pos.column;

            // Boundary check
            if(end_row < 0 || end_row > 7 || end_column < 0 || end_column > 7)
                return false;

            // Same position check
            if(curr_row == end_row && curr_column == end_column)
                return false;

            piececolor color = this->get_color();

            int direction = (color == piececolor::WHITE) ? -1 : 1;

            int starting_row = (color == piececolor::WHITE) ? 6 : 1;

            piece* target = board.get(p);

            int row_diff = end_row - curr_row;
            int col_diff = end_column - curr_column;

            // Diagonal capture
            if(abs(col_diff) == 1 && row_diff == direction){

                if(target != nullptr){
                    return color != target->get_color();
                }
            }

            return false;

        }
};
