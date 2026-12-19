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
            if(!is_valid(pos)) return;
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

        // Displays the entire board
        void display(){
            
            for(int i=0;i<8;i++){
                for(int j=0;j<8;j++){
                    if(squares[i][j] == nullptr){
                        cout<<". ";
                    }else{
                        cout<<squares[i][j]->get_symbol()<<" ";
                    }
                }
                cout<<endl;
            }
        }

        void movePiece(position start, position end){

            piece* p = get(start);

            if(p == nullptr) return;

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

        ~Board(){
            for(int i=0;i<8;i++){
                for(int j=0;j<8;j++){
                    delete squares[i][j];
                }
            }
        }


};