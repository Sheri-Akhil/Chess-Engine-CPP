#pragma once
#include "piece.h"
#include "Board.h"
class rook : public piece{
    public:
        rook(piececolor c,position p) : piece(c,piecetype::ROOK,p){}

        bool isValidMove(position p,Board &board) override{
            int end_row = p.row;
            int end_column = p.column;

            // Now we need to check whether we can move to the end position
            // Before that we need to get the curr position of he piece in the board

            int curr_row = this->pos.row;
            int curr_column = this->pos.column;

            // First check that end position is valid
            if(end_row < 0 || end_row > 7 || end_column < 0 || end_column > 7) return false;

            // Either a row or column should match with starting position
            if((curr_row != end_row) && (curr_column != end_column)){
                return false;
            }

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

            

            // Now there are no pieces in between now,we should check 
            // that if piece is there in the final square that should be of opposite colour

            piece* target = board.get(p);

            if((target!=nullptr) &&  (this->color == target->get_color())){
                return false;
            }

            return true;

        }

        bool can_attack(position p, Board &board)override{
            return isValidMove(p,board);
        }
};
