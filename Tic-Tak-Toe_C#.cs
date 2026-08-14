using System;
using System.Collections.Generic;
using System.Threading;

class TicTacToeGame
{
    private static Random random = new Random();
    private static List<char> screen = new List<char> { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' };
    private const char player = 'X';
    private const char computer = 'O';

    static void Main()
    {
        bool running = true;
        DrawWindow();

        while (running)
        {
            PlayerTurn();
            DrawWindow();
            if (CheckWinner() || CheckTie())
            {
                if (CheckForRestart())
                {
                    Restart();
                    continue;
                }
                else
                {
                    running = false;
                    break;
                }
            }

            ComputerTurn();
            DrawWindow();
            if (CheckWinner() || CheckTie())
            {
                if (CheckForRestart())
                {
                    Restart();
                    continue;
                }
                else
                {
                    running = false;
                    break;
                }
            }
        }
    }

    static void DrawWindow()
    {
        Thread.Sleep(500);
        Console.Clear();
        Console.WriteLine("GAME:\t\t\tHELP:");

        for (int i = 0; i < screen.Count; i += 3)
        {
            Console.WriteLine($" {screen[i]} | {screen[i + 1]} | {screen[i + 2]} \t\t {i + 1} | {i + 2} | {i + 3}");
            if (i != 6)
            {
                Console.WriteLine("---|---|---\t\t---|---|---");
            }
        }
    }

    static void PlayerTurn()
    {
        while (true)
        {
            try
            {
                Console.Write("please enter number of block you want to choice (1-9): ");
                int choice = int.Parse(Console.ReadLine());

                if (choice >= 1 && choice <= 9)
                {
                    choice--;
                    if (screen[choice] == ' ')
                    {
                        screen[choice] = player;
                        break;
                    }
                    else
                    {
                        Console.WriteLine("This block is already taken!");
                    }
                }
                else
                {
                    Console.WriteLine("Invalid input! Please enter 1-9.");
                }
            }
            catch (FormatException)
            {
                Console.WriteLine("Invalid input! Please enter a number.");
            }
        }
    }

    static void ComputerTurn()
    {
        List<int> emptyCells = new List<int>();
        for (int i = 0; i < screen.Count; i++)
        {
            if (screen[i] == ' ')
            {
                emptyCells.Add(i);
            }
        }

        if (emptyCells.Count > 0)
        {
            int choice = emptyCells[random.Next(emptyCells.Count)];
            screen[choice] = computer;
        }
    }

    static bool CheckWinner()
    {
        int[][] winList = new int[][]
        {
            new int[] {0, 1, 2}, new int[] {3, 4, 5}, new int[] {6, 7, 8},
            new int[] {0, 3, 6}, new int[] {1, 4, 7}, new int[] {2, 5, 8},
            new int[] {0, 4, 8}, new int[] {2, 4, 6}
        };

        foreach (var combo in winList)
        {
            if (screen[combo[0]] != ' ' &&
                screen[combo[0]] == screen[combo[1]] &&
                screen[combo[1]] == screen[combo[2]])
            {
                WinCheck(screen[combo[0]]);
                return true;
            }
        }
        return false;
    }

    static void WinCheck(char check)
    {
        if (check == player)
        {
            Console.WriteLine("YOU WIN!");
        }
        else if (check == computer)
        {
            Console.WriteLine("YOU LOSE!");
        }
    }

    static bool CheckTie()
    {
        foreach (char cell in screen)
        {
            if (cell == ' ')
            {
                return false;
            }
        }
        Console.WriteLine("TIE!");
        return true;
    }

    static void Restart()
    {
        for (int i = 0; i < screen.Count; i++)
        {
            screen[i] = ' ';
        }
        Console.Clear();
        DrawWindow();
    }

    static bool CheckForRestart()
    {
        Console.Write("do you want to restart the game? (y or n): ");
        string choice = Console.ReadLine()?.ToLower();
        return choice == "y";
    }
}