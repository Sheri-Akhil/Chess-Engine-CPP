#pragma once
#include "piece.h"
#include "Board.h"
class queen : public piece{
    public:
        queen(piececolor c,position p) : piece(c,piecetype::QUEEN,p){}

        bool isValidMove(position p,Board &board){
            int end_row = p.row;
            int end_column = p.column;

            int curr_row = this->pos.row;
            int curr_column = this->pos.column;

            // First check that end position is valid
            if(end_row < 0 || end_row > 7 || end_column < 0 || end_column > 7) return false;

            bool is_diagonal = abs(end_row-curr_row) == abs(end_column-curr_column);
            bool is_straight = (curr_row == end_row) || (curr_column == end_column);

            if(!is_diagonal && !is_straight){
                return false;
            }

            if((curr_row == end_row) && (curr_column == end_column)){
                return false;
            }

            if(is_diagonal){
                int i_step=0,j_step=0;
                if(end_row > curr_row){
                    //Bottom
                    if(end_column > curr_column){
                        // Right
                        i_step = 1;
                        j_step = 1;
                    }else{
                        i_step = 1;
                        j_step = -1;
                    }
                }else{
                    // Top
                    if(end_column > curr_column){
                        // Right
                        i_step = -1;
                        j_step = 1;
                    }else{
                        i_step = -1;
                        j_step = -1;
                    }
                }
                int i=curr_row + i_step,j=curr_column + j_step;

                while(i != end_row && j != end_column){
                    if(board.get(position(i,j)) != nullptr){
                        return false;
                    }
                    i += i_step;
                    j += j_step;
                }

            }else{
                // Same as rook logic
                // Now to move there should not be any pieces in between
                if(curr_row == end_row){
                    // Horizontal movement

                    int st = curr_column;
                    int end = end_column;
                    if(st > end){
                        swap(st,end);
                    }
                    if(st == end) return false;
                    for(int j=st+1;j<=end-1;j++){
                        if(board.get(position(curr_row,j)) != nullptr){
                            return false;
                        }
                    }
                }else if(curr_column == end_column){
                    // Vertical movement

                    int st = curr_row;
                    int end = end_row;
                    if(st > end){
                        swap(st,end);
                    }
                    if(st == end) return false;
                    for(int i=st+1;i<=end-1;i++){
                        if(board.get(position(i,curr_column)) != nullptr){
                            return false;
                        }
                    }
                }

            }

            piece* target = board.get(position(end_row,end_column));

            if(target != nullptr){
                return this->get_color() != target->get_color();
            }

            return true;
        }

        bool can_attack(position p, Board &board)override{
            return isValidMove(p,board);
        }
};
