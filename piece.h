#pragma once

#include"position.h"

class Board;
// enum class is like a classifier or a special datatype
enum class piececolor{ // For color
    WHITE,
    BLACK
};

enum class piecetype{ // For piece_type
    KING,
    QUEEN,
    ROOK,
    BISHOP,
    KNIGHT,
    PAWN
};


class piece{
    protected:
        piececolor color;
        piecetype type;
        position pos;
        bool has_moved = false;
    
    public:
        
        piece(piececolor c,piecetype t,position p)
            : color(c) , type(t) , pos(p) {}

        virtual bool isValidMove(position p,Board &board) = 0;

        virtual bool can_attack(position p, Board &board) = 0;

        piececolor get_color(){
            return this->color;
        }

        piecetype get_type(){
            return this->type;
        }

        position get_position(){
            return this->pos;
        }

        void set_position(position p){
            this->pos = p;
        }

        bool get_has_moved(){
            return this->has_moved;
        }

        void set_has_moved(bool value){
            this->has_moved = value;
        }

        char get_symbol(){
            if(color == piececolor::WHITE){
                switch(type){
                    case piecetype::ROOK : return 'R';
                    case piecetype::KNIGHT : return 'N';
                    case piecetype::BISHOP : return 'B';
                    case piecetype::QUEEN : return 'Q';
                    case piecetype::KING : return 'K';
                    case piecetype::PAWN : return 'P';
                }
            }else{
                switch(type){
                    case piecetype::ROOK : return 'r';
                    case piecetype::KNIGHT : return 'n';
                    case piecetype::BISHOP : return 'b';
                    case piecetype::QUEEN : return 'q';
                    case piecetype::KING : return 'k';
                    case piecetype::PAWN : return 'p';
                }
            }
            return '?';
        }

        virtual ~piece() = default;
        
};

