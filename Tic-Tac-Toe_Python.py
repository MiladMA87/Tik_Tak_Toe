import random
import os
import time

def drawWindow(screen):
    time.sleep(0.5)
    os.system("cls")
    print("GAME:", "\t"*3, "HELP:")
    for i in range(0, len(screen), 3):
        print(f" {screen[i]} | {screen[i+1]} | {screen[i+2]} \t\t {i+1} | {i+2} | {i+3}")
        if i != 6:
            print("---|---|---\t\t---|---|---")

def playerTurn(screen, player):
    while True:
        try:
            choice = int(input("please enter number of block you want to choice (1-9): "))
            if 1 <= choice <= 9:
                choice -= 1
                if screen[choice] == ' ':
                    screen[choice] = player
                    break
                else:
                    print("This block is already taken!")
            else:
                print("Invalid input! Please enter 1-9.")
        except ValueError:
            print("Invalid input! Please enter a number.")

def computerTurn(screen, computer):
    empty_cells = [i for i in range(len(screen)) if screen[i] == ' ']
    if empty_cells:
        choice = random.choice(empty_cells)
        screen[choice] = computer

def checkWinner(screen, player, computer):
    def winCheck(check):
        if check == player:
            print("YOU WIN!")
        elif check == computer:
            print("YOU LOSE!")
    
    winList = (
        [0,1,2],[3,4,5],[6,7,8],[0,3,6],
        [1,4,7],[2,5,8],[0,4,8],[2,4,6]
    )
    
    for i in winList:
        if screen[i[0]] != ' ' and screen[i[0]] == screen[i[1]] == screen[i[2]]:
            winCheck(screen[i[0]])
            return True
    return False

def checkTie(screen):
    if all(cell != ' ' for cell in screen):
        print("TIE!")
        return True
    return False

def restart(screen):
    for i in range(len(screen)):
        screen[i] = ' '
    os.system("cls")
    drawWindow(screen)

def checkForRestart():
    choice = input("do you want to restart the game? (y or n): ").lower()
    return choice == "y"

def main():
    running = True
    screen = [' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ']
    player = 'X'
    computer = 'O'
    drawWindow(screen)
    
    while running:
        playerTurn(screen, player)
        drawWindow(screen)
        if checkWinner(screen, player, computer) or checkTie(screen):
            if checkForRestart():
                restart(screen)
                continue
            else:
                running = False
                break

        computerTurn(screen, computer)
        drawWindow(screen)
        if checkWinner(screen, player, computer) or checkTie(screen):
            if checkForRestart():
                restart(screen)
                continue
            else:
                running = False
                break

if __name__ == "__main__":
    main()