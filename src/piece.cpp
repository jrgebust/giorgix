#include <iostream>
#include <string>
#include <cstdlib>
#include <cstdio>
#include <sstream>
#include <iterator>
#include <cmath>
#include <algorithm>
#include <cassert>
#include "piece.h"
#include "square.h"
#include "move.h"
#include "board.h"
#include "gamestate.h"

using namespace std;

static int knightpond[MAX_WIDTH][MAX_HEIGHT] ={
{0,2,3,3,3,3,2,0},
{2,3,4,4,4,4,3,2},
{3,5,9,9,9,9,5,3},
{3,4,6,7,7,6,5,3},
{3,4,6,8,8,6,4,3},
{3,4,5,4,4,5,4,3},
{2,3,4,4,4,4,3,2},
{0,2,3,3,3,3,2,0}};

static int rookpond[MAX_WIDTH][MAX_HEIGHT] ={
{20,20,20,20,20,20,20,20},
{25,25,25,25,25,25,25,25},
{0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0},
{2,2,2,2,2,2,2,2},
{5,5,5,6,6,5,5,5}};

static int bishoppond[MAX_WIDTH][MAX_HEIGHT] ={
{5,6,6,6,6,6,6,5},
{6,7,7,7,7,7,7,6},
{6,7,8,8,8,8,7,6},
{6,9,8,9,9,8,9,6},
{6,7,8,9,9,8,7,6},
{6,7,8,8,8,8,7,6},
{6,7,7,7,7,7,7,6},
{5,6,6,6,6,6,6,5}};

static int queenpond[MAX_WIDTH][MAX_HEIGHT] ={
{25,25,25,25,25,25,25,25},
{20,20,20,20,20,20,20,20},
{10,10,10,10,10,10,10,10},
{0,0,0,5,5,0,0,0},
{4,0,0,5,5,0,0,0},
{0,4,0,0,0,0,0,0},
{0,0,4,3,4,0,0,0},
{0,0,0,4,0,0,0,0}};

static int pawnpond[MAX_WIDTH][MAX_HEIGHT] ={
{0,0,0,0,0,0,0,0},
{20,20,20,20,20,20,20,20},
{15,15,18,18,18,18,15,15},
{1,1,1,8,8,1,1,1},
{5,1,6,8,8,6,1,5},
{8,8,6,6,6,6,8,8},
{10,10,6,0,0,6,10,10},
{0,0,0,0,0,0,0,0}};

static int kingpond[MAX_WIDTH][MAX_HEIGHT] ={
{0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0},
{8,6,6,2,2,6,6,8},
{15,15,10,1,3,8,15,15}};

Piece::Piece(Color color, PieceType type) {
	setColor(color);
	setType(type);
	setMoves(0);
}

Piece::Piece(Square* square, Color color, PieceType type) {
	setSquare(square);
	setColor(color);
	setType(type);
	setMoves(0);
}

int Piece::getMoves() {
	return moves; 
}

void Piece::setMoves(int moves) {
	this->moves = moves;
}

Color Piece::getColor() const {
	return color;
}

void Piece::setColor(Color color) {
	this->color = color;
}

Color Piece::getOppColor() const {
	return (color == COLOR_WHITE) ? COLOR_BLACK : COLOR_WHITE;
}

PieceType Piece::getType() const {
	return type;
}
void Piece::setType(PieceType type) {
	this->type = type;
}

int	Piece::getAbsoluteValue() const {
	return absoluteValue;
}

void Piece::setAbsoluteValue(int value) {
	absoluteValue = value;
}

int Piece::getPositionalValue() const {
	return positionalValue;
}

void Piece::setPositionalValue(int value) {
	positionalValue = value;
}

Square* Piece::getSquare() const {
	return currentSquare;
}

void Piece::setSquare(Square* square) {
	currentSquare = square;
}

void Piece::addAttackedSquares(Square* square) {
	attackedSquares.push_back(square);
	square->addAttackingPiece(this);
}

void Piece::removeAttackedSquares(Square* square) {
	erase(attackedSquares, square);
	square->removeAttackingPiece(this);
}

void Piece::clearAttackedSquares() {
	for(auto s : attackedSquares) {
		s->removeAttackingPiece(this);	
	}
	attackedSquares.clear();
}

vector<Square *>* Piece::getAttackedSquares() {
	return &attackedSquares;
}

void Piece::addMoveOptions(unsigned int move) {
	moveOptions.push_back(move);
}

void Piece::removeMoveOptions(unsigned int move) {
	std::erase(moveOptions, move);
}

void Piece::clearMoveOptions() {
	moveOptions.clear();
}

vector<unsigned int>* Piece::getMoveOptions() {
	return &moveOptions;
}

void Piece::displayMoveOptions() {
	cout << "#MoveOptions=[ ";
	for(auto mOption : moveOptions) {
		Move m(getSquare()->getBoard(), mOption);
		cout << m.getString() << " ";
	}
	cout << "]" << endl; 
}

void Piece::displayAttackedSquares() {
	cout << "#AttackedSquares=[ ";
	for(auto s : attackedSquares) {
		cout << s->getString() << " "; 
	}
	cout << "]" << endl; 
}

string Piece::getString() {
	string s = (getColor() == COLOR_WHITE) ? "W" : "B";
	switch(getType()) {
		case TYPE_PAWN:
			s.append("P");
			break;
		case TYPE_KNIGHT:
			s.append("N");
			break;
		case TYPE_BISHOP:
			s.append("B");
			break;
		case TYPE_ROOK:
			s.append("R");
			break;
		case TYPE_KING:
			s.append("K");
			break;
		case TYPE_QUEEN:
			s.append("Q");
			break;		
		default:
			break;
	}
	return s;
}

string Piece::getFENString() {
	bool uppercase = (getColor() == COLOR_WHITE);	
	string s;
	switch(getType()) {
		case TYPE_PAWN:
			s.append("P");
			break;
		case TYPE_KNIGHT:
			s.append("N");
			break;
		case TYPE_BISHOP:
			s.append("B");
			break;
		case TYPE_ROOK:
			s.append("R");
			break;
		case TYPE_KING:
			s.append("K");
			break;
		case TYPE_QUEEN:
			s.append("Q");
			break;		
		default:
			break;
	}
	if(!uppercase)
		transform(s.begin(), s.end(), s.begin(), ::tolower);
	return s;
}

string Piece::getLongString() {
	string s = getString();
	s.append("[");
	s.append(getSquare()->getString());
	s.append("]");
	return s;
}

int Piece::getPond() const {
	if(Square* thisSquare = getSquare())
		return getPond(thisSquare->getX(), thisSquare->getY());
	return 0;
}

int Piece::getPond(int x, int y) const {
	int ny = getColor() == COLOR_WHITE ? MAX_HEIGHT - y - 1 : y;
	return pondTable[ny][x];
}

/*********/
/* PAWN */
/*********/

Pawn::Pawn(Color color) : Piece(color, TYPE_PAWN) {
	setAbsoluteValue(100);
	setPositionalValue(100);
	pondTable = pawnpond;
}

Pawn::Pawn(Square* square, Color color) : Piece(square, color, TYPE_PAWN) {
	setAbsoluteValue(100);
	setPositionalValue(100);
	pondTable = pawnpond;
}

void Pawn::calculate() {
	calculateInternal(true);
}

void Pawn::calculateInternal(bool rebuildAttacks) {
	Square* thisSquare = getSquare();
	Board* b = thisSquare->getBoard();
	int x = thisSquare->getX();
	int y = thisSquare->getY();

	clearMoveOptions();

	if (rebuildAttacks)
    	clearAttackedSquares();
	
	int j = (getColor() == COLOR_WHITE) ? 1 : -1;

	// Generate valid move options for capturing in adyacent diagonal squares in front of pawn
	for(int i = -1; i < 2; i+= 2) {
		Square* captureSquare = b->getSquare(x+i, y+j);
		if(captureSquare) {
			if (rebuildAttacks)
				addAttackedSquares(captureSquare);			
			Piece* pieceOnCaptureSquare = captureSquare->getPiece();

			bool opponentPieceOnCaptureSquare = pieceOnCaptureSquare && pieceOnCaptureSquare->getColor() != getColor();
			bool squareAvailableForEnPassant = !pieceOnCaptureSquare &&
				captureSquare == b->getGameState()->getSquareEnPassant() &&
				b->getGameState()->getTurn() == getColor();

			//if there is an opponent piece on this square or if the square is an en passant option from previous move
			if (opponentPieceOnCaptureSquare || squareAvailableForEnPassant) {
				unsigned int move = 0;
				move |= ((unsigned int)thisSquare->getX() << 9);
				move |= ((unsigned int)thisSquare->getY() << 6);
				move |= ((unsigned int)(x+i) << 3);
				move |= (unsigned int)(y+j);
				if(((getColor() == COLOR_WHITE) && (y+j) == (MAX_HEIGHT - 1)) ||
				((getColor() == COLOR_BLACK) && ((y+j) == 0))) {
					addMoveOptions((move|(PROMOTION_BISHOP << 12)));
					addMoveOptions((move|(PROMOTION_KNIGHT << 12)));
					addMoveOptions((move|(PROMOTION_ROOK << 12)));
					addMoveOptions((move|(PROMOTION_QUEEN << 12)));
				}
				else {
					addMoveOptions(move);
				}
			}
		}
	}

	// Generate valid move options for advancing pawn one or two squares to the front
	Square* advance1Square = b->getSquare(x, y+j);
	bool canAdvance1Square = advance1Square && !advance1Square->getPiece();
	if (canAdvance1Square) {
		unsigned int move = 0;
		move |= ((unsigned int)getSquare()->getX() << 9);
		move |= ((unsigned int)getSquare()->getY() << 6);
		move |= ((unsigned int)(x) << 3);
		move |= (unsigned int)(y+j);
		if(((getColor()==COLOR_WHITE)&&(y+j) == (MAX_HEIGHT - 1)) ||
				((getColor()==COLOR_BLACK) && ((y+j) == 0))) {
			addMoveOptions((move|(PROMOTION_BISHOP << 12)));
			addMoveOptions((move|(PROMOTION_KNIGHT << 12)));
			addMoveOptions((move|(PROMOTION_ROOK << 12)));
			addMoveOptions((move|(PROMOTION_QUEEN << 12)));
		}
		else if(((getColor() == COLOR_WHITE) && y >= 1) ||
			((getColor() == COLOR_BLACK) && y <= 6)) {
			addMoveOptions(move);
		}

		Square* advance2Square = b->getSquare(x, y+(2*j));
		bool canAdvance2Square = advance2Square && !advance2Square->getPiece();
		bool pawnHasntMoved = (getColor() == COLOR_WHITE && y == 1) || (getColor() == COLOR_BLACK && y == 6);
		if(pawnHasntMoved && canAdvance2Square) {
			move = 0;
			move |= ((unsigned int)getSquare()->getX() << 9);
			move |= ((unsigned int)getSquare()->getY() << 6);
			move |= ((unsigned int)(x) << 3);
			move |= (unsigned int)(y+(2*j));
			addMoveOptions(move);
		}
	}
}

void Pawn::update(Move* m) {
    Square* thisSquare = getSquare();

    const bool rebuildAttacks = thisSquare == m->getOldSquare() || thisSquare == m->getNewSquare() || getAttackedSquares()->empty();

    calculateInternal(rebuildAttacks);
	//calculate();
}

/*********/
/* KNIGHT */
/*********/

Knight::Knight(Color color) : Piece(color, TYPE_KNIGHT) {
	setAbsoluteValue(300);
	setPositionalValue(300);
	pondTable = knightpond;
}

Knight::Knight(Square* square, Color color) : Piece(square, color, TYPE_KNIGHT) {
	setAbsoluteValue(300);
	setPositionalValue(300);
	pondTable = knightpond;
}

void Knight::calculate() {
	Square* thisSquare = getSquare();
	Board* b = thisSquare->getBoard();
	int x = thisSquare->getX();
	int y = thisSquare->getY();

	clearMoveOptions();
	clearAttackedSquares();

	static constexpr int offsets[8][2] = {
        {-2, -1}, {-2,  1},
        {-1, -2}, {-1,  2},
        { 1, -2}, { 1,  2},
        { 2, -1}, { 2,  1}
    };

	for (const auto& [dx, dy] : offsets) {
        Square* target = b->getSquare(x + dx, y + dy);

        if (!target)
            continue;

        addAttackedSquares(target);

        Piece* occupant = target->getPiece();

        if (!occupant || occupant->getColor() != getColor()) {
            const unsigned int move = static_cast<unsigned int>(x) << 9 |
								static_cast<unsigned int>(y) << 6 |
								static_cast<unsigned int>(x + dx) << 3 |
								static_cast<unsigned int>(y + dy);
            addMoveOptions(move);
        }
    }
}

void Knight::update(Move* m) {
	Square* thisSquare = getSquare();
    Square* oldS = m->getOldSquare();
    Square* newS = m->getNewSquare();

	// If the knight itself moved, recalculate everything.
    if (thisSquare == oldS || thisSquare == newS) {
        calculate();
        return;
    }

 	const int x = thisSquare->getX();
    const int y = thisSquare->getY();

	const unsigned int source = (static_cast<unsigned int>(x) << 9) | (static_cast<unsigned int>(y) << 6);
	auto& options = *getMoveOptions();

	auto updateSquare = [&](Square* target) {
        const int nx = target->getX();
        const int ny = target->getY();

        const int dx = std::abs(nx - x);
        const int dy = std::abs(ny - y);

        // Is this square attacked by the knight?
        if (!((dx == 1 && dy == 2) || (dx == 2 && dy == 1))) {
            return;
        }

        const unsigned int move = source | (static_cast<unsigned int>(nx) << 3) | static_cast<unsigned int>(ny);

        Piece* occupant = target->getPiece();

        const bool available = !occupant || occupant->getColor() != getColor();

        auto it = std::ranges::find(options, move);
        if (available) {
            if (it == options.end())
                options.push_back(move);
        }
        else {
            if (it != options.end())
                options.erase(it);
        }
    };

    updateSquare(oldS);
    updateSquare(newS);
}

/*********/
/* BISHOP */
/*********/

Bishop::Bishop(Color color) : Piece(color, TYPE_BISHOP) {
	setAbsoluteValue(300);
	setPositionalValue(300);
	pondTable = bishoppond;
}

Bishop::Bishop(Square* square, Color color) : Piece(square, color, TYPE_BISHOP) {
	setAbsoluteValue(300);
	setPositionalValue(300);
	pondTable = bishoppond;
}

void Bishop::calculate() {
	Square* thisSquare = getSquare();
	Board* b = thisSquare->getBoard();
	int x = thisSquare->getX();
	int y = thisSquare->getY();

	clearMoveOptions();
	clearAttackedSquares();

	constexpr int directions[4][2] = {
        {-1, -1},
        {-1,  1},
        { 1, -1},
        { 1,  1}
    };

	for (const auto& [dx, dy] : directions) {
        for (int i = 1; ; ++i) {
            const int nx = x + i * dx;
            const int ny = y + i * dy;

            Square* target = b->getSquare(nx, ny);

            if (!target)
                break;

            addAttackedSquares(target);

            Piece* occupant = target->getPiece();

            if (!occupant || occupant->getColor() != getColor()) {
                const unsigned int move = static_cast<unsigned int>(x) << 9 |
        							static_cast<unsigned int>(y) << 6 |
                    				static_cast<unsigned int>(nx) << 3 |
                    				static_cast<unsigned int>(ny);

                addMoveOptions(move);
            }

            if (occupant)
                break;
        }
    }
}

void Bishop::update(Move* m) {
	Square* thisSquare = getSquare();
    Square* oldS = m->getOldSquare();
    Square* newS = m->getNewSquare();

    // Full calculation if the bishop moved or was restored.
    if (thisSquare == oldS || thisSquare == newS || getAttackedSquares()->empty()) {
        calculate();
        return;
    }

    Board* b = thisSquare->getBoard();

    const int x = thisSquare->getX();
    const int y = thisSquare->getY();

    auto getDirectionMask = [&](int nx, int ny) -> unsigned int {
        const int dx = nx - x;
        const int dy = ny - y;

        if (dx == 0 || std::abs(dx) != std::abs(dy))
            return 0;

        return 1u << ((dx > 0 ? 2 : 0) | (dy > 0 ? 1 : 0));
    };

    const unsigned int dirtyMask = getDirectionMask(oldS->getX(), oldS->getY()) | getDirectionMask(newS->getX(), newS->getY());

    if (!dirtyMask)
        return;

    // Remove attacked squares belonging to affected rays.
    std::erase_if(*getAttackedSquares(), [&](Square* s) {
        if (dirtyMask & getDirectionMask(s->getX(), s->getY())) {
            s->removeAttackingPiece(this);
            return true;
        }

        return false;
    });

    // Remove move options belonging to affected rays.
    std::erase_if(*getMoveOptions(), [&](unsigned int move) {
        const int nx = (move >> 3) & 7;
        const int ny = move & 7;

        return (dirtyMask & getDirectionMask(nx, ny)) != 0;
    });

    static constexpr int directions[4][2] = {
        {-1, -1},
        {-1,  1},
        { 1, -1},
        { 1,  1}
    };

    const unsigned int source = (static_cast<unsigned int>(x) << 9) | (static_cast<unsigned int>(y) << 6);

    const Color color = getColor();

    // Recalculate only affected rays.
    for (int d = 0; d < 4; ++d) {
        if (!(dirtyMask & (1u << d)))
            continue;

        const auto& [dx, dy] = directions[d];

        int nx = x + dx;
        int ny = y + dy;

        while (Square* target = b->getSquare(nx, ny)) {
            addAttackedSquares(target);

            Piece* occupant = target->getPiece();

            if (!occupant || occupant->getColor() != color) {
                const unsigned int move = source | (static_cast<unsigned int>(nx) << 3) | static_cast<unsigned int>(ny);

                addMoveOptions(move);
            }

            if (occupant)
                break;

            nx += dx;
            ny += dy;
        }
    }
}

/*********/
/* ROOK */
/*********/

Rook::Rook(Color color) : Piece(color, TYPE_ROOK) {
	setAbsoluteValue(500);
	setPositionalValue(500);
	pondTable = rookpond;
}

Rook::Rook(Square* square, Color color) : Piece(square, color, TYPE_ROOK) {
	setAbsoluteValue(500);
	setPositionalValue(500);
	pondTable = rookpond;
}

void Rook::calculate() {
	Square* thisSquare = getSquare();
	Board* b = thisSquare->getBoard();
	int x = thisSquare->getX();
	int y = thisSquare->getY();

	clearMoveOptions();
	clearAttackedSquares();

	constexpr int directions[4][2] = {
		{ 1, 0},
		{ 0, 1},
		{-1, 0},
		{ 0,-1}
	};

	for (const auto& [dx, dy] : directions) {
        for (int i = 1; ; ++i) {
            const int nx = x + i * dx;
            const int ny = y + i * dy;

            Square* target = b->getSquare(nx, ny);

            if (!target)
                break;

            addAttackedSquares(target);

            Piece* occupant = target->getPiece();

            if (!occupant || occupant->getColor() != getColor()) {
                const unsigned int move = static_cast<unsigned int>(x) << 9 |
        							static_cast<unsigned int>(y) << 6 |
                    				static_cast<unsigned int>(nx) << 3 |
                    				static_cast<unsigned int>(ny);

                addMoveOptions(move);
            }

            if (occupant)
                break;
        }
    }
}

void Rook::update(Move* m) {
	Square* thisSquare = getSquare();
    Square* oldS = m->getOldSquare();
    Square* newS = m->getNewSquare();

    Piece* movedPiece = m->getConsumed() ? newS->getPiece() : oldS->getPiece();

    const bool isCastling = movedPiece && movedPiece->getType() == TYPE_KING && std::abs(newS->getX() - oldS->getX()) == 2;

    if (isCastling || thisSquare == oldS || thisSquare == newS || getAttackedSquares()->empty()) {
        calculate();
        return;
    }

    Board* b = thisSquare->getBoard();

    const int x = thisSquare->getX();
    const int y = thisSquare->getY();

    auto getDirectionMask = [&](int nx, int ny) -> unsigned int {
        const int dx = nx - x;
        const int dy = ny - y;

        if (dy == 0) {
            if (dx > 0) return 1u;
            if (dx < 0) return 4u;
        }

        if (dx == 0) {
            if (dy > 0) return 2u;
            if (dy < 0) return 8u;
        }

        return 0;
    };

    const unsigned int dirtyMask = getDirectionMask(oldS->getX(), oldS->getY()) | getDirectionMask(newS->getX(), newS->getY());

    if (!dirtyMask)
        return;

    // Remove attack associations for affected rays.
    std::erase_if(*getAttackedSquares(), [&](Square* s) {
        if (dirtyMask & getDirectionMask(s->getX(), s->getY())) {
            s->removeAttackingPiece(this);
            return true;
        }

        return false;
    });

    // Remove move options for affected rays.
    std::erase_if(*getMoveOptions(), [&](unsigned int move) {
        const int nx = (move >> 3) & 7;
        const int ny = move & 7;

        return (dirtyMask & getDirectionMask(nx, ny)) != 0;
    });

    static constexpr int directions[4][2] = {
        { 1,  0},
        { 0,  1},
        {-1,  0},
        { 0, -1}
    };

    const unsigned int source = (static_cast<unsigned int>(x) << 9) | (static_cast<unsigned int>(y) << 6);

    const Color color = getColor();

    // Recalculate only affected rays.
    for (int d = 0; d < 4; ++d) {
        if (!(dirtyMask & (1u << d)))
            continue;

        const auto& [dx, dy] = directions[d];

        int nx = x + dx;
        int ny = y + dy;

        while (Square* target = b->getSquare(nx, ny)) {
            addAttackedSquares(target);

            Piece* occupant = target->getPiece();

            if (!occupant || occupant->getColor() != color) {
                const unsigned int move = source | (static_cast<unsigned int>(nx) << 3) | static_cast<unsigned int>(ny);

                addMoveOptions(move);
            }

            if (occupant)
                break;

            nx += dx;
            ny += dy;
        }
    }
}

/*********/
/* QUEEN */
/*********/

Queen::Queen(Color color) : Piece(color, TYPE_QUEEN) {
	setAbsoluteValue(900);
	setPositionalValue(900);
	pondTable = queenpond;
}

Queen::Queen(Square* square, Color color) : Piece(square, color, TYPE_QUEEN) {
	setAbsoluteValue(900);
	setPositionalValue(900);
	pondTable = queenpond;
}

void Queen::calculate() {
	Square* thisSquare = getSquare();
	Board* b = thisSquare->getBoard();
	int x = thisSquare->getX();
	int y = thisSquare->getY();

	clearMoveOptions();
	clearAttackedSquares();

	constexpr int directions[8][2] = {
		{-1, -1},
        {-1,  1},
        { 1, -1},
        { 1,  1},
		{ 1,  0},
		{ 0,  1},
		{-1,  0},
		{ 0, -1}
	};

	for (const auto& [dx, dy] : directions) {
        for (int i = 1; ; ++i) {
            const int nx = x + i * dx;
            const int ny = y + i * dy;

            Square* target = b->getSquare(nx, ny);

            if (!target)
                break;

            addAttackedSquares(target);

            Piece* occupant = target->getPiece();

            if (!occupant || occupant->getColor() != getColor()) {
                const unsigned int move = static_cast<unsigned int>(x) << 9 |
        							static_cast<unsigned int>(y) << 6 |
                    				static_cast<unsigned int>(nx) << 3 |
                    				static_cast<unsigned int>(ny);

                addMoveOptions(move);
            }

            if (occupant)
                break;
        }
    }
}

void Queen::update(Move* m) {
Square* thisSquare = getSquare();
    Square* oldS = m->getOldSquare();
    Square* newS = m->getNewSquare();

    // Full calculation if the queen moved or was restored.
    if (thisSquare == oldS || thisSquare == newS || getAttackedSquares()->empty()) {
        calculate();
        return;
    }

    Board* b = thisSquare->getBoard();

    const int x = thisSquare->getX();
    const int y = thisSquare->getY();

    auto getDirectionMask = [&](int nx, int ny) -> unsigned int {
        const int dx = nx - x;
        const int dy = ny - y;

        // Orthogonal directions.
        if (dy == 0) {
            if (dx > 0) return 16u;
            if (dx < 0) return 64u;
            return 0;
        }

        if (dx == 0) {
            if (dy > 0) return 32u;
            if (dy < 0) return 128u;
            return 0;
        }

        // Diagonal directions.
        if (std::abs(dx) == std::abs(dy)) {
            return 1u << ((dx > 0 ? 2 : 0) | (dy > 0 ? 1 : 0));
        }

        return 0;
    };

    const unsigned int dirtyMask =
        getDirectionMask(oldS->getX(), oldS->getY()) |
        getDirectionMask(newS->getX(), newS->getY());

    if (!dirtyMask)
        return;

    // Remove attack associations for affected rays.
    std::erase_if(*getAttackedSquares(), [&](Square* s) {
        if (dirtyMask & getDirectionMask(s->getX(), s->getY())) {
            s->removeAttackingPiece(this);
            return true;
        }

        return false;
    });

    // Remove move options for affected rays.
    std::erase_if(*getMoveOptions(), [&](unsigned int move) {
        const int nx = (move >> 3) & 7;
        const int ny = move & 7;

        return (dirtyMask & getDirectionMask(nx, ny)) != 0;
    });

    static constexpr int directions[8][2] = {
        {-1, -1},
        {-1,  1},
        { 1, -1},
        { 1,  1},
        { 1,  0},
        { 0,  1},
        {-1,  0},
        { 0, -1}
    };

    const unsigned int source = (static_cast<unsigned int>(x) << 9) | (static_cast<unsigned int>(y) << 6);

    const Color color = getColor();

    // Recalculate only affected rays.
    for (int d = 0; d < 8; ++d) {
        if (!(dirtyMask & (1u << d)))
            continue;

        const auto& [dx, dy] = directions[d];

        int nx = x + dx;
        int ny = y + dy;

        while (Square* target = b->getSquare(nx, ny)) {
            addAttackedSquares(target);

            Piece* occupant = target->getPiece();

            if (!occupant || occupant->getColor() != color) {
                const unsigned int move = source | (static_cast<unsigned int>(nx) << 3) | static_cast<unsigned int>(ny);

                addMoveOptions(move);
            }

            if (occupant)
                break;

            nx += dx;
            ny += dy;
        }
    }
}

/*********/
/* KING */
/*********/
King::King(Color color) : Piece(color, TYPE_KING) {
	setAbsoluteValue(10000);
	setPositionalValue(10000);
	pondTable = kingpond;
}

King::King(Square* square, Color color) : Piece(square, color, TYPE_KING) {
	setAbsoluteValue(10000);
	setPositionalValue(10000);
	pondTable = kingpond;
}

void King::calculate() {
	Square* thisSquare = getSquare();
	Board* b = thisSquare->getBoard();
	int x = thisSquare->getX();
	int y = thisSquare->getY();
	clearMoveOptions();
	clearAttackedSquares();

	vector<Piece *>::iterator i;

	for(int i = -1; i < 2; i++) 
		for(int j = -1; j < 2; j++) 
			if(i != 0 || j != 0) {
					Square* checkingSquare = b->getSquare(x+i,y+j);
					if(checkingSquare) {
						vector<Piece *>* l = checkingSquare->getAttackingPieces(getOppColor());
							addAttackedSquares(checkingSquare);
							Piece* checkingPiece = checkingSquare->getPiece();
							if(((checkingPiece &&
								(checkingPiece->getColor() != getColor())) || (!checkingPiece)) && l->empty()) {
								unsigned int move = 0;
								move |= ((unsigned int)thisSquare->getX() << 9);
								move |= ((unsigned int)thisSquare->getY() << 6);
								move |= ((unsigned int)(x+i) << 3);
								move |= (unsigned int)(y+j);
								addMoveOptions(move);
							}
					}
				}

	/* Check castles */
	if(!getMoves() && x == 4 && y == (getColor() == COLOR_WHITE ? 0 : 7) &&
		thisSquare->getAttackingPieces(getOppColor())->empty()) {
	
		/* Check long castle */
		Piece* pieceOnCorner = b->getSquare(0,y)->getPiece();
		Square* minus1Square = b->getSquare(x-1,y);
		Square* minus2Square = b->getSquare(x-2,y);
		Square* minus3Square = b->getSquare(x-3,y);
		if (!minus1Square->getPiece() &&
			!minus2Square->getPiece() &&
			!minus3Square->getPiece() &&
			minus1Square->getAttackingPieces(getOppColor())->empty() &&
			minus2Square->getAttackingPieces(getOppColor())->empty() &&
			pieceOnCorner &&
			pieceOnCorner->getType() == TYPE_ROOK &&
			pieceOnCorner->getColor() == getColor() &&
			!pieceOnCorner->getMoves()) {
			unsigned int move = 0;
			move |= ((unsigned int)thisSquare->getX() << 9);
			move |= ((unsigned int)thisSquare->getY() << 6);
			move |= ((unsigned int)(x-2) << 3);
			move |= (unsigned int)(y);
			addMoveOptions(move);
		}

		/* Check short castle */
		pieceOnCorner = b->getSquare(MAX_WIDTH-1,y)->getPiece();
		Square* plus1Square = b->getSquare(x+1,y);
		Square* plus2Square = b->getSquare(x+2,y);
		if (!plus1Square->getPiece() &&
			!plus2Square->getPiece() &&
			plus1Square->getAttackingPieces(getOppColor())->empty() &&
			plus2Square->getAttackingPieces(getOppColor())->empty() &&
			pieceOnCorner &&
			pieceOnCorner->getType() == TYPE_ROOK &&
			pieceOnCorner->getColor() == getColor() &&
			!pieceOnCorner->getMoves()) {
			unsigned int move = 0;
			move |= ((unsigned int)thisSquare->getX() << 9);
			move |= ((unsigned int)thisSquare->getY() << 6);
			move |= ((unsigned int)(x+2) << 3);
			move |= (unsigned int)(y);
			addMoveOptions(move);
		}
	}
}

void King::update(Move*) {
	calculate();
	//TODO: update piece state with just the last 
	//move to avoid calculating everything again
}







