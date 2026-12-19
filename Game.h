#pragma once
#include "Board.h"
#include "pawn.h"
#include "queen.h"
#include "king.h"
#include "rook.h"
#include "bishop.h"
#include "knight.h"


class Game{
    Board board;
    bool whiteturn;

    public:
        Game(){
            whiteturn = true;
            initialize();
        }

        void initialize(){
            // Logic to initialize board(Place the pieces in their respective position)
            
            for(int i=0;i<8;i++){
                // Place pawns
                board.place(new pawn(piececolor::WHITE,position(6,i)),position(6,i));
                board.place(new pawn(piececolor::BLACK,position(1,i)),position(1,i));
            }

            // Place Mojar pieces one by one
            //Rook
            board.place(new rook(piececolor::WHITE,position(7,0)),position(7,0));
            board.place(new rook(piececolor::BLACK,position(0,0)),position(0,0));

            //knight
            board.place(new knight(piececolor::WHITE,position(7,1)),position(7,1));
            board.place(new knight(piececolor::BLACK,position(0,1)),position(0,1));
            
            //Bishop
            board.place(new bishop(piececolor::WHITE,position(7,2)),position(7,2));
            board.place(new bishop(piececolor::BLACK,position(0,2)),position(0,2));

            //Queen
            board.place(new queen(piececolor::WHITE,position(7,3)),position(7,3));
            board.place(new queen(piececolor::BLACK,position(0,3)),position(0,3));

            //King
            board.place(new king(piececolor::WHITE,position(7,4)),position(7,4));
            board.place(new king(piececolor::BLACK,position(0,4)),position(0,4));

            //Bishop
            board.place(new bishop(piececolor::WHITE,position(7,5)),position(7,5));
            board.place(new bishop(piececolor::BLACK,position(0,5)),position(0,5));
            
            //Knight
            board.place(new knight(piececolor::WHITE,position(7,6)),position(7,6));
            board.place(new knight(piececolor::BLACK,position(0,6)),position(0,6));

            //Rook
            board.place(new rook(piececolor::WHITE,position(7,7)),position(7,7));
            board.place(new rook(piececolor::BLACK,position(0,7)),position(0,7));

        }

        void switchturn(){
            whiteturn = !whiteturn;
        }

        void startGame(){
            while(true){
                // Display the board
                board.display();

                // Enter the move
                int sr,sc,er,ec;

                cout<<"Enter the startrow and startcolumn: ";
                cin>> sr >> sc;
                cout<<endl;
                cout<<"Enter the Endrow and EndColumn: ";
                cin>> er >> ec;
                cout<<endl;

                if(!board.is_valid(position(sr,sc)) || !board.is_valid(position(er,ec))){
                    cout<<"The move is invalid"<<endl;
                    continue;
                }

                piece*p = board.get(position(sr,sc));

                if(p == nullptr){
                    cout<<"There is no piece at that position! "<< endl;
                    continue;
                }
                
                if(whiteturn){
                    if(p->get_color() != piececolor::WHITE){
                        cout<< "Invalid Move!" << endl;
                        continue;
                    }
                }else{
                    if(p->get_color() != piececolor::BLACK){
                        cout<< "Invalid Move!" << endl;
                        continue;
                    }
                }

                if(!p->isValidMove(position(er,ec),board)){
                    cout<< "Invalid Move!"<< endl;
                    continue;
                }

                // The move is valid make the move
                board.movePiece(position(sr,sc),position(er,ec));

                switchturn();
            }
        }




};