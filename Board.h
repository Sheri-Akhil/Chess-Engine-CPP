#pragma once
#include "piece.h"
#include "position.h"
#include <iostream>
using namespace std;

class Board{
    protected:
        piece* squares[8][8];
    
    public:
        Board(){
            for(int i=0;i<8;i++){
                for(int j=0;j<8;j++){
                    squares[i][j] = nullptr;
                }
            }
        }

        // checking the boundary conditions
        bool is_valid(position pos){
            if(pos.row >=0 && pos.row <= 7 && pos.column >=0 && pos.column <=7){
                return true;
            }
            
            return false;
        }

        // Place a piece
        void place(piece* p,position pos){
            if(!is_valid(pos) || p == nullptr) return;
            squares[pos.row][pos.column] = p;
            p->set_position(pos);
        }

        // Get a piece
        piece* get(position pos){
            if(!is_valid(pos)) return nullptr;
            return squares[pos.row][pos.column];
        }

        // Remove a piece
        void remove(position pos){
            if(!is_valid(pos)) return;
            squares[pos.row][pos.column] = nullptr;
        }

        void replace(piece*p , position pos){
            if(!is_valid(pos) || p == nullptr) return;
            piece* target = get(pos);
            if(target != nullptr){
                delete target;
            }
            squares[pos.row][pos.column] = p;
            p->set_position(pos);
        }

        // Displays the entire board
        void display(){

            cout<<"   a b c d e f g h "<<endl;
            
            for(int i=0;i<8;i++){
                cout<<" "<< 8-i<<" ";
                for(int j=0;j<8;j++){
                    if(squares[i][j] == nullptr){
                        cout<<". ";
                    }else{
                        cout<<squares[i][j]->get_symbol()<<" ";
                    }
                }
                cout<<" "<< 8-i<<" ";
                cout<<endl;
            }

            cout<<"   a b c d e f g h "<<endl;
        }

        void movePiece(position start, position end){

            piece* p = get(start);

            if(p == nullptr) return;

            if(p->get_type() == piecetype::KING && abs(start.column - end.column) == 2){
                // Castling case

                int row = start.row;
                int col_diff = end.column - start.column;

                bool kingside = col_diff > 0;
                int start_col = kingside ? 7 : 0;
                int end_col = kingside ? 5 : 3;
                piece* rook = get(position(row,start_col));
                if(rook == nullptr) return;

                
                // Move the king
                remove(start);
                place(p,end);

                // Move the rook
                remove(position(row,start_col));
                place(rook,position(row,end_col));

                p->set_has_moved(true);
                rook->set_has_moved(true);

                return;

            }

            p->set_has_moved(true);

            piece* target = get(end);

            // Delete captured piece
            if(target != nullptr){
                delete target;
            }

            // Remove piece from starting position
            remove(start);

            // Place it at destination
            place(p,end);
        }

        bool is_legal_enpassant(position start, position end, position captured){
            piece* moving = get(start);
            piece* captured_ = get(captured);

            if(moving == nullptr || captured_ == nullptr) return false;

            remove(start);
            remove(captured);
            place(moving,end);

            bool check = is_king_inCheck(moving->get_color());

            // Restore the board
            remove(end);
            place(moving,start);
            place(captured_,captured);

            return !check;

        }

        void move_en_passant(position start, position end, position captured_pos){

            piece* moving = get(start);
            piece* captured = get(captured_pos);

            if(moving == nullptr || captured == nullptr)
                return;

            // Delete the captured pawn
            delete captured;
            remove(captured_pos);

            // Move the capturing pawn
            remove(start);
            place(moving,end);

            moving->set_has_moved(true);
        }
        position get_king(piececolor color){
            for(int i=0;i<8;i++){
                for(int j=0;j<8;j++){
                    if((squares[i][j]!=nullptr && squares[i][j] ->get_type() == piecetype::KING) && squares[i][j]->get_color() == color){
                        return position(i,j);
                    }
                }
            }

            return position(-1,-1);
        }

        bool is_attacked(position target , piececolor color){
            for(int i=0;i<8;i++){
                for(int j=0;j<8;j++){
                    piece* p = squares[i][j];

                    if(p!=nullptr && p->get_color() != color){
                        if(p->can_attack(target,*this)){
                            return true;
                        }
                    }
                }
            }

            return false;
        }

        bool is_king_inCheck(piececolor color){
            position king_pos = get_king(color);
            if(!is_valid(king_pos)){
                cout<<"There is no king!"<<endl;
                return false;
            }

            // We see if it is attacked by any pieces of opposite color
            return is_attacked(king_pos,color);
        }

        piece* move_temporaily(position start,position end){
            piece* p = get(start);
            if(p == nullptr) return nullptr;
            piece* target = get(end);

            // Remove piece from starting position
            remove(start);

            // Place it at destination
            place(p,end);

            return target;
        }

        bool is_legal(position start,position end){
            // simple logic temporarily make the move see if king in check if yes undo the move and return
            if(!is_valid(start) || !is_valid(end))
                return false;

            piece* moving = get(start);

            if(moving == nullptr)
                return false;

            // Special case for castling
            if(moving->get_type() == piecetype::KING){
                int row = start.row;
                int col_diff = end.column - start.column;

                if(abs(col_diff) == 2){ // castling
                    if(start.row != end.row || start.column != 4) return false;
                    bool kingside = col_diff > 0;

                    if(!can_castle(moving->get_color(),kingside)){
                        return false;
                    }
                    return true;
                }
            }

            if(!moving->isValidMove(end, *this))
                return false;

            
            piececolor color = moving->get_color();
            piece*target = move_temporaily(start,end);

            if(target != nullptr && target->get_type() == piecetype::KING){
                return false;
            }
            bool is_check = is_king_inCheck(color);

            // Undo the move
            place(get(end),start);
            remove(end);
            place(target,end);
           
            if(is_check){
                return false;
            }

            return true;
        }

        bool hasLegalMoves(piececolor color){
            for(int i=0;i<8;i++){
                for(int j=0;j<8;j++){
                    // For every piece check if there is a legal move
                    piece* p = squares[i][j];
                    if(p != nullptr && p->get_color() == color){
                        for(int r=0;r<8;r++){
                            for(int c=0;c<8;c++){
                                position start = position(i,j);
                                position end = position(r,c);

                                if(is_legal(start,end)){
                                    return true;    
                                }
                            }
                        }
                    }
                }
            }

            return false;
        }

        bool is_checkmate(piececolor color){

            bool check = is_king_inCheck(color);
            bool moves = hasLegalMoves(color);

            return check && !moves;
        }

        bool is_stalemate(piececolor color){
            if(is_king_inCheck(color)){
                return false;
            }

            return !hasLegalMoves(color);
        }

        bool can_castle(piececolor color, bool kingside){
            // Get the row based on color
            int row = (color == piececolor::WHITE) ? 7 : 0;

            // Get the pieces 
            piece*king = get(position(row,4));
            piece*rook = kingside ? get(position(row,7)) : get(position(row,0));

            // verify the pieces
            if(king == nullptr || rook == nullptr) return false;
            if(king->get_type() != piecetype::KING || rook->get_type() != piecetype::ROOK) return false;
            if(king->get_color() != color || rook->get_color() != color) return false;

            // Now pieces should not have moved
            if(king->get_has_moved() == true || rook->get_has_moved() == true) return false;

            // King should not be in check
            if(is_king_inCheck(color)) return false;
            
            // The squares between should be empty
            if(kingside){
                if(get(position(row,5)) != nullptr || get(position(row,6)) != nullptr) return false;
            }else{
                if(get(position(row,1)) != nullptr || get(position(row,2)) != nullptr || get(position(row,3)) != nullptr){
                    return false;
                }
            }

            // The King should not cross any attacked square
            int middle_col = kingside ? 5 : 3;
            int destinaltion_col = kingside ? 6 : 2;

            if(is_attacked(position(row,middle_col),color) || is_attacked(position(row,destinaltion_col),color)){
                return false;
            }

            return true;
            
        }

        ~Board(){
            for(int i=0;i<8;i++){
                for(int j=0;j<8;j++){
                    delete squares[i][j];
                }
            }
        }


};
