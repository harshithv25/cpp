#!/usr/bin/env python3
import re
from math import ceil

text = '''Generated Numbers: 36 29 70 40 1 59 68 29 29 11 98 73 69 72 19 59 7 44 35 8 71 62 86 30 75

Initial BST (Inorder): 1 7 8 11 19 29 29 29 30 35 36 40 44 59 59 62 68 69 70 71 72 73 75 86 98


Deleting 10th inserted number (11)...
BST after deletion (Inorder): 1 7 8 19 29 29 29 30 35 36 40 44 59 59 62 68 69 70 71 72 73 75 86 98


Deleting 15th inserted number (19)...
BST after deletion (Inorder): 1 7 8 29 29 29 30 35 36 40 44 59 59 62 68 69 70 71 72 73 75 86 98


Deleting 20th inserted number (8)...
BST after deletion (Inorder): 1 7 29 29 29 30 35 36 40 44 59 59 62 68 69 70 71 72 73 75 86 98


Replacing each key with its successor and deleting largest...
BST after replacement (Inorder): 29 7 36 29 29 30 35 40 44 59 59 62 68 69 70 71 72 73 75 86 98
'''

# --- Simple BST matching the C++ behaviour (duplicates go to right) ---
class Node:
    def __init__(self, key):
        self.key = key
        self.left = None
        self.right = None

def insert(node, key):
    if node is None:
        return Node(key)
    if key < node.key:
        node.left = insert(node.left, key)
    else:
        node.right = insert(node.right, key)
    return node

def findMin(node):
    while node and node.left:
        node = node.left
    return node

def deleteNode(node, key):
    if node is None:
        return None
    if key < node.key:
        node.left = deleteNode(node.left, key)
    elif key > node.key:
        node.right = deleteNode(node.right, key)
    else:
        # found
        if node.left is None:
            return node.right
        elif node.right is None:
            return node.left
        temp = findMin(node.right)
        node.key = temp.key
        node.right = deleteNode(node.right, temp.key)
    return node

def inorder(node, out=None):
    if out is None:
        out = []
    if node is None:
        return out
    inorder(node.left, out)
    out.append(node.key)
    inorder(node.right, out)
    return out

# replaceKey: match C++ logic (BST search, first match) -> replace that node's key
def replaceKey(node, oldKey, newKey):
    if node is None:
        return
    if oldKey < node.key:
        replaceKey(node.left, oldKey, newKey)
    elif oldKey > node.key:
        replaceKey(node.right, oldKey, newKey)
    else:
        node.key = newKey

def replaceWithSuccessor(root):
    keys = inorder(root)
    for i in range(len(keys)-1):
        replaceKey(root, keys[i], keys[i+1])
    root = deleteNode(root, keys[-1])
    return root

# --- ASCII printer (top-down layout) ---

def computePositions(node, depth, pos, nextX, spacing, maxDepth):
    if node is None:
        return nextX
    nextX = computePositions(node.left, depth+1, pos, nextX, spacing, maxDepth)
    x = nextX * spacing
    y = depth * 3
    pos[node] = (x,y)
    nextX += 1
    maxDepth[0] = max(maxDepth[0], depth)
    nextX = computePositions(node.right, depth+1, pos, nextX, spacing, maxDepth)
    return nextX


def placeStringOnGrid(grid, row, col, s):
    if row < 0 or row >= len(grid):
        return
    for i,ch in enumerate(s):
        c = col + i
        if 0 <= c < len(grid[row]):
            if grid[row][c] == ' ':
                grid[row][c] = ch


def drawConnector(grid, px, py, cx, cy):
    steps = abs(cy - py)
    if steps <= 0:
        return
    for i in range(1, steps+1):
        row = py + i * (1 if cy > py else -1)
        col = px + round((cx - px) * (i/steps))
        if 0 <= row < len(grid) and 0 <= col < len(grid[row]):
            if col == px:
                ch = '|'
            elif col < px:
                ch = '/'
            else:
                ch = '\\'
            if grid[row][col] == ' ':
                grid[row][col] = ch


def printAsciiTree(root, title=None):
    if title:
        print(title)
    if root is None:
        print("(empty)\n")
        return
    pos = {}
    nextX = 0
    spacing = 6
    maxDepth = [0]
    computePositions(root, 0, pos, nextX, spacing, maxDepth)
    rows = maxDepth[0] * 3 + 3
    cols = max(80, (len(pos)+1)*spacing + 20)
    grid = [list(' ' * cols) for _ in range(rows)]
    for n,(x,y) in pos.items():
        s = str(n.key)
        col = x - len(s)//2
        placeStringOnGrid(grid, y, col, s)
    for n,(px,py) in pos.items():
        if n.left and n.left in pos:
            cx,cy = pos[n.left]
            drawConnector(grid, px, py, cx, cy)
        if n.right and n.right in pos:
            cx,cy = pos[n.right]
            drawConnector(grid, px, py, cx, cy)
    for line in grid:
        print(''.join(line).rstrip())
    print()

# --- Parsing the provided output text ---

def parse_numbers_line(text):
    m = re.search(r'Generated Numbers:\s*(.*)', text)
    if not m:
        return []
    nums = re.findall(r'-?\d+', m.group(1))
    return [int(x) for x in nums]

def parse_deletions(text):
    # find lines like "Deleting 10th inserted number (11)..."
    res = []
    for m in re.finditer(r'Deleting\s+(\d+)(?:st|nd|rd|th) inserted number \((-?\d+)\)', text):
        pos = int(m.group(1))
        val = int(m.group(2))
        res.append((pos, val))
    return res

has_replace = 'Replacing each key with its successor' in text

nums = parse_numbers_line(text)
dels = parse_deletions(text)

# Replay
root = None
for v in nums:
    root = insert(root, v)

printAsciiTree(root, title='Initial BST (visual):')

# process deletions in order found
for pos,val in dels:
    # the printed position is 1-based; but we'll delete by value (matches C++ deletion call)
    print(f'Deleting {pos}th inserted number ({val}) and visualizing:')
    root = deleteNode(root, val)
    printAsciiTree(root, title='BST after deletion (visual):')

if has_replace:
    print('Replacing each key with its successor and deleting largest...')
    root = replaceWithSuccessor(root)
    printAsciiTree(root, title='BST after replacement (visual):')

# also print final inorder for reference
print('Final inorder:', ' '.join(str(x) for x in inorder(root)))
