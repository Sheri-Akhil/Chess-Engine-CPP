#pragma once
#include "Board.h"
#include "pawn.h"
#include "queen.h"
#include "king.h"
#include "rook.h"
#include "bishop.h"
#include "knight.h"
#include <unordered_map>


class Game{
    Board board;
    bool whiteturn;
    position pawn_double_move = position(-1,-1);
    bool enpassant_available = false;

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

        position convert_pos(string s){
            int row = 8 - (s[1]-'0');
            int col = s[0] - 'a';

            return position(row,col);
        }

        bool can_promote(piececolor color,position end){
            piece* p = board.get(end);
            int final_row = (color == piececolor::BLACK) ? 7 : 0;
            if(p != nullptr && p->get_type() == piecetype::PAWN && p->get_color() == color && end.row == final_row){
                return true;
            }

            return false;
        }

        bool can_enpassant(position start, position end){
            if(!enpassant_available){
                return false;
            }

            piece* moving = board.get(start);
            piece* target = board.get(pawn_double_move);

            if(moving == nullptr || target == nullptr) return false;
            if(moving->get_type() != piecetype::PAWN || target->get_type() != piecetype::PAWN){
                return false;
            }
            if(moving->get_color() == target->get_color()) return false;

            int row_diff = end.row - start.row;
            int col_diff = end.column - start.column;

            if(start.row != pawn_double_move.row) return false;
            if(abs(col_diff) != 1) return false;

            int direction = moving->get_color() == piececolor::WHITE ? -1 : 1;

            if(row_diff != direction) return false;

            if(end.row != pawn_double_move.row + direction || end.column != pawn_double_move.column){
                return false;
            }

            if(board.get(end) != nullptr){
                return false;
            }

            return true;
        }

        void startGame(){
            while(true){
                // Display the board
                board.display();

                piececolor current = (whiteturn) ? piececolor::WHITE : piececolor::BLACK;

                if(board.is_checkmate(current)){
                    cout << (whiteturn? "Checkmate! Black Wins" : "Checkmate! White Wins") << endl;
                    return;
                }

                if(board.is_stalemate(current)){
                    cout<<"Draw by stalemate!"<<endl;
                    return;
                }

                if(board.is_king_inCheck(piececolor::WHITE)){
                    cout << "WARNING: White king is in CHECK!" << endl;
                }

                if(board.is_king_inCheck(piececolor::BLACK)){
                    cout << "WARNING: Black king is in CHECK!" << endl;
                }

                // Enter the move
                string st,e;

                cout<<"Enter the starting position: ";
                cin >> st;

                cout<<"Enter the ending position: ";
                cin >> e;

                if(st.length() != 2 || e.length() != 2 ||
                    st[0] < 'a' || st[0] > 'h' ||
                    e[0] < 'a' || e[0] > 'h' ||
                    st[1] < '1' || st[1] > '8' ||
                    e[1] < '1' || e[1] > '8'){
                    cout << "Invalid position!" << endl;
                    continue;
                }

                position start = convert_pos(st);
                position end = convert_pos(e);

                if(!board.is_valid(start) || !board.is_valid(end)){
                    cout<<"The move is invalid"<<endl;
                    continue;
                }

                piece*p = board.get(start);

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

                

                bool legal = false;

                if(can_enpassant(start,end)){
                    legal = board.is_legal_enpassant(start,end,pawn_double_move);
                }else{
                    legal = board.is_legal(start,end);
                }

                if(!legal){
                    cout << "Illegal move!" << endl;
                    continue;
                }


                // The move is valid make the move
                if(can_enpassant(start,end)){
                    board.move_en_passant(start,end,pawn_double_move);
                }else{
                    board.movePiece(start,end);
                }

                if(p->get_type() == piecetype::PAWN && abs(end.row - start.row) == 2){
                    pawn_double_move = end;
                    enpassant_available = true;
                }else{
                    enpassant_available = false;
                }

                if(can_promote(current,end)){
                    piece* promoted = nullptr;
                    while(true){
                        cout<<"Which piece do you Want to promote to: "<< endl;
                        cout<<"1.Queen "<<endl
                        <<"2.Rook" <<endl << "3.Knight"<<endl<<"4.Bishop"<<endl;
                        int choice;
                        cout<<"Enter the Choice Number: ";
                        cin >> choice;
                        
                        switch(choice){
                            case 1:
                                promoted = new queen(current,end);
                                break;
                            case 2:
                                promoted = new rook(current,end);
                                break;
                            case 3:
                                promoted = new knight(current,end);
                                break;
                            case 4:
                                promoted = new bishop(current,end);
                                break;
                            default:
                                cout<<"Invalid choice Enter a valid choice(1-4)"<<endl;
                        }
                    }
                    if(promoted != nullptr)
                        board.replace(promoted,end);

                }

                switchturn();
            }
        }




};
