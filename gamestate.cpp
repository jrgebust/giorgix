#include <iostream>
#include <iterator>
#include <cstdlib>
#include <cmath>
#include <ctime>
#include <set>
#include "gamestate.h"
#include "board.h"
#include "piece.h"
#include "square.h"
#include "move.h"	

using namespace std;

int bestEval;
//bool debugflag;

GameState::GameState() {
	setBoard(new Board());
	getBoard()->setInitialPosition();
	setTurn(COLOR_WHITE);
	
	for(int i = 0; i < MAX_WIDTH; i++) 
		for(int j = 0; j < MAX_HEIGHT; j++) 
			if(getBoard()->getSquare(i,j)->getPiece())
				getBoard()->addPiece(getBoard()->getSquare(i,j)->getPiece());
}

GameState::GameState(Color turn) {
	setBoard(new Board());
	getBoard()->setInitialPosition();
	setTurn(turn);
}

void GameState::copyObj(const GameState& gSource) {
	/* TODO: is this algorithm better than copying each square and each piece? */

	//cout << "copyObj!!!!!!!" << endl;
	Board* sourceBoard = gSource.board; 	
	GameState* origin = sourceBoard->getGameState(); 

	setBoard(new Board());
	
	setTurn(origin->getTurn());
	
	list<Piece*>* whitePieces = origin->getBoard()->getPieces(COLOR_WHITE);
	list<Piece*>* blackPieces = origin->getBoard()->getPieces(COLOR_BLACK);

	list<Piece*>::reverse_iterator i;
	list<Square*>::iterator si;
	list<Square*>* attackedSquares;
	list<Move*>::iterator mi;
	list<Move*>* options;
	for(i = whitePieces->rbegin(); i != whitePieces->rend(); i++) {
		Piece* p = *i;
		Square* s = getBoard()->getSquare(p->getSquare()->getX(), p->getSquare()->getY());
		switch(p->getType()) {
			case TYPE_PAWN:
				s->setPiece(new Pawn(s, p->getColor()));
				break;
			case TYPE_BISHOP:
				s->setPiece(new Bishop(s, p->getColor()));
				break;
			case TYPE_KNIGHT:
				s->setPiece(new Knight(s, p->getColor()));
				break;
			case TYPE_ROOK:
				s->setPiece(new Rook(s, p->getColor()));
				break;
			case TYPE_QUEEN:
				s->setPiece(new Queen(s, p->getColor()));
				break;
			case TYPE_KING:
				s->setPiece(new King(s, p->getColor()));
				getBoard()->setKing(p->getColor(), s->getPiece());
				break;
		}

		/*attackedSquares = p->getAttackedSquares();
		for(si = attackedSquares->begin(); si != attackedSquares->end(); si++) {
 			Square *aSquare = *si;
 			s->getPiece()->addAttackedSquares(getBoard()->getSquare(aSquare->getX(),aSquare->getY()));
		}

		options = p->getMoveOptions();
		for(mi = options->begin(); mi != options->end(); mi++) {
 			Move *opMove = *mi;
 			s->getPiece()->addMoveOptions(new Move(getBoard(), opMove->getString()));
		}*/ 
	}

	for(i = blackPieces->rbegin(); i != blackPieces->rend(); i++) {
		Piece* p = *i;
		Square* s = getBoard()->getSquare(p->getSquare()->getX(), p->getSquare()->getY());
		switch(p->getType()) {
			case TYPE_PAWN:
				s->setPiece(new Pawn(s, p->getColor()));
				break;
			case TYPE_BISHOP:
				s->setPiece(new Bishop(s, p->getColor()));
				break;
			case TYPE_KNIGHT:
				s->setPiece(new Knight(s, p->getColor()));
				break;
			case TYPE_ROOK:
				s->setPiece(new Rook(s, p->getColor()));
				break;
			case TYPE_QUEEN:
				s->setPiece(new Queen(s, p->getColor()));
				break;
			case TYPE_KING:
				s->setPiece(new King(s, p->getColor()));
				getBoard()->setKing(p->getColor(), s->getPiece());
				break;
		}

		/*attackedSquares = p->getAttackedSquares();
		for(si = attackedSquares->begin(); si != attackedSquares->end(); si++) {
			Square *aSquare = *si;
			s->getPiece()->addAttackedSquares(getBoard()->getSquare(aSquare->getX(),aSquare->getY()));
		}
		options = p->getMoveOptions();
		for(mi = options->begin(); mi != options->end(); mi++) {
			Move *opMove = *mi;
			s->getPiece()->addMoveOptions(new Move(getBoard(), opMove->getString()));
		}*/ 
	}

	//pastMoves = gSource.pastMoves;
	//moveOptions = gSource.moveOptions;
	
	/*
	getBoard()->setInitialPosition();
	setTurn(COLOR_WHITE);

	for(int i = 0; i < MAX_WIDTH; i++) 
		for(int j = 0; j < MAX_HEIGHT; j++) 
			if(getBoard()->getSquare(i,j)->getPiece())
				getBoard()->addPiece(getBoard()->getSquare(i,j)->getPiece());

	list<string> history = gSource.pastMoves;
	list<string>::iterator i;
	for(i = history.begin(); i != history.end(); i++) {
		string s = *i;
		Move *m = new Move(getBoard(), s);
		makeBlindMove(m);
	}
*/
	//Board* sourceBoard = gSource.board;
	Square *sOrigin = gSource.squareEnPassant;
	if(sOrigin) {
		Square* s = getBoard()->getSquare(sOrigin->getX(), sOrigin->getY());
		squareEnPassant = s;
	}
	
	getBoard()->setEval(origin->getBoard()->getEval());
}

GameState::GameState(const GameState& gSource) {
	copyObj(gSource);
}

GameState& GameState::operator= (const GameState& gSource) {
	copyObj(gSource);
	return *this;
}

GameState::~GameState() {
	delete getBoard();
	setBoard(NULL);
}

Board* GameState::getBoard() {
	return board;
}

void GameState::setBoard(Board* board) {
	this->board = board;
	if(board)
		board->setGameState(this);
}


Color GameState::getTurn() {
	return turn;
}

Color GameState::getOppTurn() {
	return (turn == COLOR_WHITE) ? COLOR_BLACK : COLOR_WHITE;
}

void GameState::setTurn(Color turn) {
	this->turn = turn;
}

void GameState::addPastMoves(string move) {
	pastMoves.insert(pastMoves.end(), move);
}

void GameState::removePastMoves(string move) {
	pastMoves.remove(move);
}

void GameState::addMoveOptions(Move* move) {
	moveOptions.push_front(move);
}

void GameState::removeMoveOptions(Move* move) {
	moveOptions.remove(move);
}

list<Move*>* GameState::getMoveOptions() {
	return &moveOptions;
}

void GameState::displayBoard() {
	getBoard()->display();
}



void GameState::displayPastMoves() {
	list<string>::iterator i;
	cout << "#PastMoves=[ ";
	for(i=pastMoves.begin(); i != pastMoves.end(); i++) {
		string s = *i;
		cout << s << " "; 
	}
	cout << "]" << endl;
}

void GameState::displayMoveOptions() {
	list<Move *>::iterator i;
	cout << "#MoveOptions=[ ";
	for(i=moveOptions.begin(); i != moveOptions.end(); i++) {
		Move* m = *i;
		cout << m->getString() << " "; 
	}
	cout << "]" << endl;
}

Square* GameState::getSquareEnPassant() {
	return squareEnPassant;
}

void GameState::setSquareEnPassant(Square* square) {
	if(getSquareEnPassant())
		getSquareEnPassant()->setEnPassant(false);
	if(square)	
		square->setEnPassant(true);
	this->squareEnPassant = square;
}

bool GameState::isLegal(Move* move) {
	// TODO: use list::find function instead
	// TODO: do not use string to compare
	list<Move *>::iterator i;
	for(i=moveOptions.begin(); i != moveOptions.end(); i++) {
		Move* m = *i;
		if (m->getString() == move->getString()) return true; 
	}
	return false;
}

void GameState::updateOtherStuff(Move* move) {

	if(move->getOldSquare()->getPiece() && move->getOldSquare()->getPiece()->getType() == TYPE_PAWN) {
		int oldy = move->getOldSquare()->getY();
		int newy =  move->getNewSquare()->getY();
		
		if(abs((oldy - newy)) == 2) {
			int x =  move->getOldSquare()->getX();
			Color color = move->getOldSquare()->getPiece()->getColor();
			setSquareEnPassant(getBoard()->getSquare(
				x,
				color == COLOR_WHITE ? (oldy + 1) : (oldy - 1))); 
			return;
		}
	}
	setSquareEnPassant(NULL);
}

int GameState::getNumberOptions() {
	return moveOptions.size();
}

class Node{
	public:
		Move* move;
		int val;
};

class Compare{
	public:
    bool operator()(Node* n1, Node* n2) { return n1->val >= n2->val; }
};

list<Move*> GameState::orderList(GameState* gameState, list<Move*> *moveOptions) {
	list<Move*> result;
	list<Move*>::iterator i;

	set<Node*,Compare> orderedSet;
	set<Node*,Compare>::iterator si;
	
	for(i = moveOptions->begin(); i != moveOptions->end(); i++) {
		Move* m = *i;
		
		Piece* me = m->getOldSquare()->getPiece();
		Piece* captured = m->getNewSquare()->getPiece();
		

		int val=0;
		Node *node = new Node();	
		node->move = m;	

		list<Piece*>* oldAttackingPieces = m->getOldSquare()->getAttackingPieces(m->getOldSquare()->getBoard()->getGameState()->getOppTurn());
		list<Piece*>* newAttackingPieces = m->getNewSquare()->getAttackingPieces(m->getOldSquare()->getBoard()->getGameState()->getOppTurn());
		list<Piece*>* myNewGuards = m->getNewSquare()->getAttackingPieces(m->getOldSquare()->getBoard()->getGameState()->getTurn());
		list<Piece*>* myOldGuards = m->getOldSquare()->getAttackingPieces(m->getOldSquare()->getBoard()->getGameState()->getTurn());
		
		me->removeAttackedSquares(m->getNewSquare());

		//cout << m->getString() << ":::" << endl;
		//cout << "oldAttackingPieces "; m->getOldSquare()->displayAttackingPieces(m->getOldSquare()->getBoard()->getGameState()->getOppTurn());
		//cout << "newAttackingPieces "; m->getNewSquare()->displayAttackingPieces(m->getNewSquare()->getBoard()->getGameState()->getOppTurn());
		//cout << "myNewGuards "; m->getNewSquare()->displayAttackingPieces(m->getOldSquare()->getBoard()->getGameState()->getTurn());
		//cout << "myOldGuards "; m->getOldSquare()->displayAttackingPieces(m->getOldSquare()->getBoard()->getGameState()->getTurn());

		//give it importance... too good to be true so we need to check if this is real
		//TODO: check en_passant
		if(captured)
			val+= captured->getAbsoluteValue();

		//If I am being attacked  I should give this one importance as I can probably get out of the way and save material.
		if(oldAttackingPieces->size() > 0) {
			Piece* minPiece = getPieceMinVal(oldAttackingPieces);
			if(myOldGuards->size() == 0) {
				val+= me->getAbsoluteValue();
			}
			else if(me->getAbsoluteValue() > minPiece->getAbsoluteValue()) { 
				val+= me->getAbsoluteValue() - minPiece->getAbsoluteValue();
			}
		}

		//If I will be attacked on next move better dont go there and dont care about more combinations, right?
		if(newAttackingPieces->size() > 0) {
			Piece* minPiece = getPieceMinVal(newAttackingPieces);
			Piece* minGuard = getPieceMinVal(myNewGuards);
			if(myNewGuards->size() == 0){
				val-= me->getAbsoluteValue();
			}
			else if(me->getAbsoluteValue() > minPiece->getAbsoluteValue()) { 
				val-= me->getAbsoluteValue() - minPiece->getAbsoluteValue();
			}
			else if(minPiece->getAbsoluteValue() < me->getAbsoluteValue() + minGuard->getAbsoluteValue()) {
				val-= me->getAbsoluteValue() + minGuard->getAbsoluteValue() - minPiece->getAbsoluteValue();
			}
		}
/*
		GameState n = *gameState;
		GameState* newState = &n;
		
		Move* move = new Move(newState->getBoard(), m->getString());

		newState->makeBlindMove(move);
		//newState->calculateOptions();	
		me->calculate();
		list<Square*>::iterator sqi;
		list<Square*>* aSquares = me->getAttackedSquares();
		for(sqi = aSquares->begin(); sqi != aSquares->end(); sqi++) {
			Square* s = *sqi;
			if(newState->getBoard()->getKing(newState->getTurn()) == s->getPiece())
				val+= 1000; 
		}*/

		node->val = val;

		orderedSet.insert(node);
	}
	
	//cout << "sortedSet:" << endl;	

	for(si = orderedSet.begin(); si != orderedSet.end(); si++) {
		Node* n = *si;
		//cout << n->move->getString() << " " << n->val << endl;
		result.push_back(n->move);
		delete n;
	}
	
	return result;
}

Piece* GameState::getPieceMinVal(list<Piece*>* pieces) {
	list<Piece*>::iterator i;
	int min = MAX_EVAL;
	Piece* winner;
	for(i = pieces->begin(); i != pieces->end(); i++) {
		Piece* p = *i;
		if(p->getAbsoluteValue() < min) {
			winner = p;
			min = p->getAbsoluteValue();
		}
	}
	return winner;
}


int GameState::getEval(GameState* gamestate, Move* m, int depth) {
	GameState n = *gamestate;
	GameState *newState = &n;
	list<Move*> mo;
	list<Move*>::iterator i;

	Move* move = new Move(newState->getBoard(), m->getString());

	newState->makeBlindMove(move);

	newState->calculateOptions();		

	if(depth == 0 || (getBoard()->getCheckMate() || getBoard()->getDraw())) {
		newState->getBoard()->calculateEval();
		return newState->getBoard()->getEval();
	}

	mo = newState->moveOptions;

	if(newState->getTurn() == COLOR_WHITE) {
		int max = -MAX_EVAL;
		for(i = mo.begin(); i != mo.end(); i++) {
			Move* mn = *i;	
			int eval = getEval(newState, mn, depth-1);
			if(eval > max) 
				max = eval;
		}
		return max;
	}

	if(newState->getTurn() == COLOR_BLACK) {
		int min = MAX_EVAL;
		for(i = mo.begin(); i != mo.end(); i++) {
			Move* mn = *i;	
			int eval = getEval(newState, mn, depth-1);
			if(eval < min) 
				min = eval;
		}
		return min;
	}
	return 0;
}

MoveNode GameState::getAlphaBeta(GameState* gameState, int depth, int alpha, int beta) {
	list<Move*> sortedList;
	list<Move*>::iterator i;
	MoveNode mn;
	Move* soFar = NULL;

	//first calculate move options for this board and enable checkmate vision
	//gameState->calculateOptions();
	//gameState->calculatePartialOptions();

	//base case
	if(depth == 0 || (gameState->getBoard()->getCheckMate() || gameState->getBoard()->getDraw())) {
		gameState->getBoard()->calculateEval();
		mn.eval = gameState->getBoard()->getEval();
		mn.move = NULL;
		return mn;
	}

	//order the list to help the algorithm do better cut-offs
	//sortedList = gameState->moveOptions;
	sortedList = orderList(gameState, &(gameState->moveOptions));

	//get into the alpha-beta base algo
	if(gameState->getTurn() == COLOR_WHITE) {
		for(i = sortedList.begin(); i != sortedList.end(); i++) {
			GameState n = *gameState;
			GameState *newState = &n;
			soFar = *i;
			Square* s1 = newState->getBoard()->getSquare(soFar->getOldSquare()->getX(),soFar->getOldSquare()->getY());
			Square* s2 = newState->getBoard()->getSquare(soFar->getNewSquare()->getX(),soFar->getNewSquare()->getY());
			Move* move = new Move(s1,s2);
			//Move* move = new Move(newState->getBoard(), soFar->getString());
			//Square* s1 = move->getOldSquare();
			//Square* s2 = move->getNewSquare();
			newState->makeBlindMove(move);
			//newState->calculatePartialOptions(s1,s2);
			newState->calculateOptions();
			//newState->displayMoveOptions();
			MoveNode a = getAlphaBeta(newState, depth-1, alpha, beta);
			if(a.eval > alpha) {
				mn.move = soFar;
				alpha = a.eval;
			}
			if(beta <= alpha)
				break;
		}
		if(!mn.move) 
			mn.move = soFar;
		mn.eval = alpha;
		return mn;
	}
	else {
		for(i = sortedList.begin(); i != sortedList.end(); i++) {
			GameState n = *gameState;
			GameState *newState = &n;
			soFar = *i;
			Square* s1 = newState->getBoard()->getSquare(soFar->getOldSquare()->getX(),soFar->getOldSquare()->getY());
			Square* s2 = newState->getBoard()->getSquare(soFar->getNewSquare()->getX(),soFar->getNewSquare()->getY());
			Move* move = new Move(s1,s2);
			//Move* move = new Move(newState->getBoard(), soFar->getString());
			//Square* s1 = move->getOldSquare();
			//Square* s2 = move->getNewSquare();
			newState->makeBlindMove(move);
			//newState->calculatePartialOptions(s1,s2);
			newState->calculateOptions();
			//cout << move->getString() << endl;
			//newState->displayMoveOptions();
			MoveNode a = getAlphaBeta(newState,  depth-1, alpha, beta);
			if(a.eval < beta) {
				mn.move = soFar;
				beta = a.eval;
			}
			if(beta <= alpha)	
				break;
		}
		if(!mn.move) 
			mn.move = soFar;
		mn.eval = beta;
		return mn;
	}
}

Move* GameState::makeBestMove() {
	Move* bestMove = NULL;	
	list<Move*>::iterator i;
	int depth = 4;

	MoveNode mn;
	mn = getAlphaBeta(this, depth, -(MAX_EVAL+1), MAX_EVAL+1);	
	bestMove = mn.move;

	if(!bestMove)
		 bestMove = moveOptions.front();
	
	if(bestMove) 
		makeMove(bestMove);

	return bestMove;
}

int GameState::makeMove(Move* move) {

	if(!move->getOldSquare())
		return -1;
	
	if(!move->getOldSquare()->getPiece())
		return -1;

	if(move->getOldSquare()->getPiece()->getColor() != getTurn())
		return -1;
	
	//validate move
	if(!isLegal(move))
		return -1;

	//add move to history
	addPastMoves(move->getString());

	//update other stuff like castle, en_passant, etc
	updateOtherStuff(move);

	//make move
	Piece* PieceToDelete = move->makeMove();

	//delete piece from board
	if(PieceToDelete) {
		getBoard()->removePiece(PieceToDelete);
		delete PieceToDelete;
		PieceToDelete = NULL;
	}
	
	//switch turn	
	if(getTurn() == COLOR_WHITE) {
		setTurn(COLOR_BLACK);
	}
	else {
		setTurn(COLOR_WHITE);
	}

	return 0;
}

int GameState::makeBlindMove(Move* move) {

	//add move to history
	addPastMoves(move->getString());

	//update other stuff like castle, en_passant, etc
	//updateOtherStuff(move);

	//make move
	Piece* PieceToDelete = move->makeMove();

	//delete piece from board
	if(PieceToDelete) {
		getBoard()->removePiece(PieceToDelete);
		delete PieceToDelete;
		PieceToDelete = NULL;
	}
	
	//switch turn	
	if(getTurn() == COLOR_WHITE) {
		setTurn(COLOR_BLACK);
	}
	else {
		setTurn(COLOR_WHITE);
	}

	return 0;
}

void GameState::calculatePartialOptions(Square* s1, Square* s2) {
	Square* oldS = s1;
	Square* newS = s2;
	Piece* me = newS->getPiece();
	list<Piece*>::iterator i;
	list<Piece*> pieces;
	list<Piece *>::iterator ip;
	list<Move *>::iterator im;
	list<Square *>::iterator is;
	list<Piece *>* lp = NULL;
	list<Square *>* ls = NULL;
	Piece* king = NULL;

	me->calculate();
	 
	pieces = *oldS->getAttackingPieces(COLOR_WHITE);
	for(i = pieces.begin(); i != pieces.end(); i++) {
		Piece* p = *i;
		if(p) {
			p->calculate();
		}
	}

	//pieces = *oldS->getAttackingPieces(COLOR_BLACK);
	for(i = pieces.begin(); i != pieces.end(); i++) {
		Piece* p = *i;
		if(p) {
			p->calculate();
		}
	}

	//pieces = *newS->getAttackingPieces(COLOR_WHITE);
	for(i = pieces.begin(); i != pieces.end(); i++) {
		Piece* p = *i;
		if(p) {
			p->calculate();
		}
	}

	//pieces = *newS->getAttackingPieces(COLOR_BLACK);
	for(i = pieces.begin(); i != pieces.end(); i++) {
		Piece* p = *i;
		if(p) {
			p->calculate();
		}
	}

	for(int j=1; j<3; j++) {
		Piece* p;
		Square *s;
		s = getBoard()->getSquare(oldS->getX(), oldS->getY()+j);
		if(s) {
			p = s->getPiece();
			if(p && p->getType() == TYPE_PAWN)
				p->calculate();
		}
		s = getBoard()->getSquare(newS->getX(), newS->getY()+j);
		if(s) {
			p = s->getPiece();
			if(p && p->getType() == TYPE_PAWN)
				p->calculate();
		}
	}

	moveOptions.clear();

	// Get own move options
	lp = getBoard()->getPieces(getTurn());
	for(ip=lp->begin(); ip != lp->end(); ip++) {
		Piece *p = *ip;
		if(p->getType() == TYPE_KING) {			
			king = p;
		}			
		//if(debugflag) { cout << "#" << p->getLongString(); p->displayMoveOptions(); }
		//cout << "#" << p->getLongString(); p->displayMoveOptions();
		list<Move *> l = *p->getMoveOptions();
		moveOptions.splice(moveOptions.end(), l, l.begin(),l.end());
	}

	//displayMoveOptions();

	// Validate king check
	list<Piece *>* ap = king->getSquare()->getAttackingPieces(getOppTurn());
	if(ap->size() > 0) {
		list<Move *> mOptions;
		//cout << "#CHECK!!!!!!!!!!!!!!" << endl;
		if(ap->size() >= 2) {
			mOptions = moveOptions; //need to copy because we are iterating and we might remove an element
			for(im=mOptions.begin(); im != mOptions.end(); im++) {
				Move* m = *im;
				if(m->getOldSquare()->getPiece()->getType() != TYPE_KING) {
					removeMoveOptions(m);
				}
			}
		}
		else if(ap->size() == 1) {
			Piece* enemy = ap->front();
			switch(enemy->getType()) {
				case TYPE_KING:
				case TYPE_PAWN:
				case TYPE_KNIGHT:
					mOptions = moveOptions; //need to copy because we are iterating and we might remove an element
					for(im=mOptions.begin(); im != mOptions.end(); im++) {
						Move* m = *im;
						if(m->getOldSquare()->getPiece()->getType() != TYPE_KING && enemy->getSquare() != m->getNewSquare()) {								
							removeMoveOptions(m);
						}
					}
					break;
				case TYPE_BISHOP:
				case TYPE_ROOK:
				case TYPE_QUEEN:
					ls = enemy->getAttackedSquares();
					mOptions = moveOptions; //need to copy because we are iterating and we might remove an element
					for(im=mOptions.begin(); im != mOptions.end(); im++) {
						Move* m = *im;
						bool saved = false;
						for(is=ls->begin(); is != ls->end(); is++) {
							Square* s = *is;
							//bishop squares
							if(((s->getX() < king->getSquare()->getX() && s->getX() > enemy->getSquare()->getX()) ||
								(s->getX() > king->getSquare()->getX() && s->getX() < enemy->getSquare()->getX())) &&
								((s->getY() < king->getSquare()->getY() && s->getY() > enemy->getSquare()->getY()) ||
								(s->getY() > king->getSquare()->getY() && s->getY() < enemy->getSquare()->getY()))) {
								if(s == m->getNewSquare()) saved = true;
							}
							//rook squares
							if(((s->getX() < king->getSquare()->getX() && s->getX() > enemy->getSquare()->getX()) ||
								(s->getX() > king->getSquare()->getX() && s->getX() < enemy->getSquare()->getX())) &&
								(s->getY() == king->getSquare()->getY())) {
								if(s == m->getNewSquare()) saved = true;
							}
							if(((s->getY() < king->getSquare()->getY() && s->getY() > enemy->getSquare()->getY()) ||
								(s->getY() > king->getSquare()->getY() && s->getY() < enemy->getSquare()->getY())) &&
								(s->getX() == king->getSquare()->getX())) {
								if(s == m->getNewSquare()) saved = true;
							}
						}
						if(m->getOldSquare()->getPiece()->getType() != TYPE_KING && enemy->getSquare() != m->getNewSquare() && !saved) {								
							removeMoveOptions(m);
						}
					}
					
					// Check king corner case
					// TODO: find a better way
					mOptions = moveOptions;
					if((enemy->getType() == TYPE_BISHOP) || (enemy->getType() == TYPE_QUEEN))
						for(im=mOptions.begin(); im != mOptions.end(); im++) {
							Move* m = *im;
							if(m->getOldSquare()->getPiece()->getType() == TYPE_KING) {
								if(abs(m->getNewSquare()->getX()-enemy->getSquare()->getX()) == abs(m->getNewSquare()->getY()-enemy->getSquare()->getY()))
									if(m->getNewSquare() != enemy->getSquare())  {
										removeMoveOptions(m);
									}
							}
						}
					if((enemy->getType() == TYPE_ROOK) || (enemy->getType() == TYPE_QUEEN))
						for(im=mOptions.begin(); im != mOptions.end(); im++) {
							Move* m = *im;
							if(m->getOldSquare()->getPiece()->getType() == TYPE_KING) {
								if((m->getNewSquare()->getX()==enemy->getSquare()->getX()) || m->getNewSquare()->getY()==enemy->getSquare()->getY())
									if(m->getNewSquare() != enemy->getSquare()) {
										removeMoveOptions(m);
									}
							}
						}
					break;

			}
		}
	}

	// Validate not moving if allowing king check 
	list<Move *> mOptions = moveOptions;
	for(im=mOptions.begin(); im != mOptions.end(); im++) {
		Move* m = *im;
		Piece* p = m->getOldSquare()->getPiece();
		if(p->getType() != TYPE_KING) {
			list<Piece *>* ap = p->getSquare()->getAttackingPieces(getOppTurn());		
			if(ap->size() > 0) {
				list<Piece *>::iterator i;
				bool foundOne = false;
				for(i = ap->begin(); i != ap->end(); i++) {
					Piece* op = *i;					
					switch(op->getType()) {
						default:
							break;
						case TYPE_BISHOP:
						case TYPE_ROOK:
						case TYPE_QUEEN:
							int diffx = p->getSquare()->getX() - op->getSquare()->getX();
							int diffy = p->getSquare()->getY() - op->getSquare()->getY();
							int s1 = diffx > 0 ? 1 : -1;
							int s2 = diffy > 0 ? 1 : -1;		
							if((op->getType() == TYPE_BISHOP) || (op->getType() == TYPE_QUEEN && (diffx && diffy))) {
								for(int i = 1; i < MAX_WIDTH; i++) {
									Square* s = getBoard()->getSquare(p->getSquare()->getX()+(i*s1), p->getSquare()->getY()+(i*s2));
									if(s) {
										if(s == king->getSquare()) {
												foundOne=true;
												break;
										}
										else if(s->getPiece())
												break;
									}
								}
							}
							if((op->getType() == TYPE_ROOK) || (op->getType() == TYPE_QUEEN && (diffx || diffy))) {
								for(int i = 1; i < MAX_WIDTH; i++) {
									if(diffx) {
										Square* s = getBoard()->getSquare(p->getSquare()->getX()+(i*s1), p->getSquare()->getY());
										if(s) {
											if(s == king->getSquare()) {
													foundOne=true;
													break;
											}
											else if(s->getPiece())
													break;
										}
									}
									if(diffy) {
										Square* s = getBoard()->getSquare(p->getSquare()->getX(), p->getSquare()->getY()+(i*s2));
										if(s) {
											if(s == king->getSquare()) {
													foundOne=true;
													break;
											}
											else if(s->getPiece())
													break;
										}
									}
								}
							}
							break;
					}

					if(foundOne && m->getNewSquare()->getPiece() != op) {
						removeMoveOptions(m);
						break;
					}
				}
			}
			
		}
	}
}

//TODO: improve king check validation cycles
void GameState::calculateOptions() {
	list<Piece *>::iterator ip;
	list<Move *>::iterator im;
	list<Square *>::iterator is;
	list<Piece *>* lp;
	list<Square *>* ls;
	Piece* king;
	moveOptions.clear();

	// calculate opponent possible moves first
	lp = getBoard()->getPieces(getOppTurn());
	for(ip=lp->begin(); ip != lp->end(); ip++) {
		Piece *p = *ip;
		p->calculate();
	}

	// Get own move options
	lp = getBoard()->getPieces(getTurn());
	for(ip=lp->begin(); ip != lp->end(); ip++) {
		Piece *p = *ip;
		if(p->getType() == TYPE_KING) {			
			king = p;
		}			
		p->calculate();
		//if(debugflag) { cout << "#" << p->getLongString(); p->displayMoveOptions(); }
		list<Move *> l = *p->getMoveOptions();
		moveOptions.splice(moveOptions.end(), l, l.begin(),l.end());
	}

	// Validate king check 
	list<Piece *>* ap = king->getSquare()->getAttackingPieces(getOppTurn());
	if(ap->size() > 0) {
		list<Move *> mOptions;
		//cout << "#CHECK!!!!!!!!!!!!!!" << endl;
		if(ap->size() >= 2) {
			mOptions = moveOptions; //need to copy because we are iterating and we might remove an element
			for(im=mOptions.begin(); im != mOptions.end(); im++) {
				Move* m = *im;
				if(m->getOldSquare()->getPiece()->getType() != TYPE_KING) {
					removeMoveOptions(m);
				}
			}
		}
		else if(ap->size() == 1) {
			Piece* enemy = ap->front();
			switch(enemy->getType()) {
				case TYPE_KING:
				case TYPE_PAWN:
				case TYPE_KNIGHT:
					mOptions = moveOptions; //need to copy because we are iterating and we might remove an element
					for(im=mOptions.begin(); im != mOptions.end(); im++) {
						Move* m = *im;
						if(m->getOldSquare()->getPiece()->getType() != TYPE_KING && enemy->getSquare() != m->getNewSquare()) {								
							removeMoveOptions(m);
						}
					}
					break;
				case TYPE_BISHOP:
				case TYPE_ROOK:
				case TYPE_QUEEN:
					ls = enemy->getAttackedSquares();
					mOptions = moveOptions; //need to copy because we are iterating and we might remove an element
					for(im=mOptions.begin(); im != mOptions.end(); im++) {
						Move* m = *im;
						bool saved = false;
						for(is=ls->begin(); is != ls->end(); is++) {
							Square* s = *is;
							//bishop squares
							if(((s->getX() < king->getSquare()->getX() && s->getX() > enemy->getSquare()->getX()) ||
								(s->getX() > king->getSquare()->getX() && s->getX() < enemy->getSquare()->getX())) &&
								((s->getY() < king->getSquare()->getY() && s->getY() > enemy->getSquare()->getY()) ||
								(s->getY() > king->getSquare()->getY() && s->getY() < enemy->getSquare()->getY()))) {
								if(s == m->getNewSquare()) saved = true;
							}
							//rook squares
							if(((s->getX() < king->getSquare()->getX() && s->getX() > enemy->getSquare()->getX()) ||
								(s->getX() > king->getSquare()->getX() && s->getX() < enemy->getSquare()->getX())) &&
								(s->getY() == king->getSquare()->getY())) {
								if(s == m->getNewSquare()) saved = true;
							}
							if(((s->getY() < king->getSquare()->getY() && s->getY() > enemy->getSquare()->getY()) ||
								(s->getY() > king->getSquare()->getY() && s->getY() < enemy->getSquare()->getY())) &&
								(s->getX() == king->getSquare()->getX())) {
								if(s == m->getNewSquare()) saved = true;
							}
						}
						if(m->getOldSquare()->getPiece()->getType() != TYPE_KING && enemy->getSquare() != m->getNewSquare() && !saved) {								
							removeMoveOptions(m);
						}
					}
					
					// Check king corner case
					// TODO: find a better way
					mOptions = moveOptions;
					if((enemy->getType() == TYPE_BISHOP) || (enemy->getType() == TYPE_QUEEN))
						for(im=mOptions.begin(); im != mOptions.end(); im++) {
							Move* m = *im;
							if(m->getOldSquare()->getPiece()->getType() == TYPE_KING) {
								if(abs(m->getNewSquare()->getX()-enemy->getSquare()->getX()) == abs(m->getNewSquare()->getY()-enemy->getSquare()->getY()))
									if(m->getNewSquare() != enemy->getSquare())  {
										removeMoveOptions(m);
									}
							}
						}
					if((enemy->getType() == TYPE_ROOK) || (enemy->getType() == TYPE_QUEEN))
						for(im=mOptions.begin(); im != mOptions.end(); im++) {
							Move* m = *im;
							if(m->getOldSquare()->getPiece()->getType() == TYPE_KING) {
								if((m->getNewSquare()->getX()==enemy->getSquare()->getX()) || m->getNewSquare()->getY()==enemy->getSquare()->getY())
									if(m->getNewSquare() != enemy->getSquare()) {
										removeMoveOptions(m);
									}
							}
						}
					break;

			}
		}
	}

	// Validate not moving if allowing king check 
	list<Move *> mOptions = moveOptions;
	for(im=mOptions.begin(); im != mOptions.end(); im++) {
		Move* m = *im;
		Piece* p = m->getOldSquare()->getPiece();
		if(p->getType() != TYPE_KING) {
			list<Piece *>* ap = p->getSquare()->getAttackingPieces(getOppTurn());		
			if(ap->size() > 0) {
				list<Piece *>::iterator i;
				bool foundOne = false;
				for(i = ap->begin(); i != ap->end(); i++) {
					Piece* op = *i;					
					switch(op->getType()) {
						default:
							break;
						case TYPE_BISHOP:
						case TYPE_ROOK:
						case TYPE_QUEEN:
							int diffx = p->getSquare()->getX() - op->getSquare()->getX();
							int diffy = p->getSquare()->getY() - op->getSquare()->getY();
							int s1 = diffx > 0 ? 1 : -1;
							int s2 = diffy > 0 ? 1 : -1;		
							if((op->getType() == TYPE_BISHOP) || (op->getType() == TYPE_QUEEN && (diffx && diffy))) {
								for(int i = 1; i < MAX_WIDTH; i++) {
									Square* s = getBoard()->getSquare(p->getSquare()->getX()+(i*s1), p->getSquare()->getY()+(i*s2));
									if(s) {
										if(s == king->getSquare()) {
												foundOne=true;
												break;
										}
										else if(s->getPiece())
												break;
									}
								}
							}
							if((op->getType() == TYPE_ROOK) || (op->getType() == TYPE_QUEEN && (diffx || diffy))) {
								for(int i = 1; i < MAX_WIDTH; i++) {
									if(diffx) {
										Square* s = getBoard()->getSquare(p->getSquare()->getX()+(i*s1), p->getSquare()->getY());
										if(s) {
											if(s == king->getSquare()) {
													foundOne=true;
													break;
											}
											else if(s->getPiece())
													break;
										}
									}
									if(diffy) {
										Square* s = getBoard()->getSquare(p->getSquare()->getX(), p->getSquare()->getY()+(i*s2));
										if(s) {
											if(s == king->getSquare()) {
													foundOne=true;
													break;
											}
											else if(s->getPiece())
													break;
										}
									}
								}
							}
							break;
					}

					if(foundOne && m->getNewSquare()->getPiece() != op) {
						removeMoveOptions(m);
						break;
					}
				}
			}
			
		}
	}

	/*if(moveOptions.size() == 0)
		cout << "#CHECK MATE!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl;	*/
	
}



