"""Run focused game regressions against a compiled supplied Game.cpp driver."""
import subprocess
import sys


def check(data, expected):
    result = subprocess.run(
        [sys.argv[1]], input=data, text=True, capture_output=True, check=True
    )
    assert result.stdout == expected, (data, result.stdout, expected)


check('1 1\n@\nU\nN\n', 'Game Over\nScore: 1\n')
check('1 3\n.@.\nR\nL\n', 'Game Over\nScore: 1\n')
check('1 3\n@#.\nR\nN\n', 'Game Over\nScore: 1\n')
check('1 3\n@**\nR\nN\nN\nN\n',
      'Round: 1\no@*\nRound: 2\noo@\nGame Over\nScore: 5\n')
check('2 3\n@**\n.**\nR\nR\nR\nD\nL\nU\n',
      'Round: 1\no@*\n.**\nRound: 2\noo@\n.**\n'
      'Round: 3\nooo\n.*@\nRound: 4\nooo\n.@o\nGame Over\nScore: 9\n')
check('1 3\n@..\nR\nN\n',
      'Round: 1\n.@.\nGame Over\nScore: 2\n')
check('1 20\n@...................\nL\nN\n', 'Game Over\nScore: 1\n')
check('2 2\n@*\n**\nR\nR\nD\nL\nU\nL\n',
      'Round: 1\no@\n**\nRound: 2\noo\n*@\n'
      'Round: 3\noo\n@o\nRound: 4\n@o\noo\nGame Over\nScore: 8\n')
print('8 regression cases passed')
