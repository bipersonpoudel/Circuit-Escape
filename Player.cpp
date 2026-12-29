#include "Player.h"

Player::Player(int r, int c) {
    row = r;
    column = c;
}

void Player::moveUp() {
    row -= 1;
}

void Player::moveDown() {
    row += 1;
}

void Player::moveLeft() {
    column -= 1;
}

void Player::moveRight() {
    column += 1;
}

void Player::pickKey() {
    hasKey = true;
}

bool Player::getKeystatus() const {
    return hasKey;
}

int Player::getRow() const {
    return row;
}

int Player::getColumn() const {
    return column;
}