# First try yielded 1602
# First try yielded 9518


### Y is rownumber starting in 1, starting in top
### X is X, starting in 1, starting at left

######### FILENAMES #########
FILENAME = 'input.txt'
#FILENAME = 'input_testcase.txt'

######### CONVERTED SIGNS #########
HAYBALE_IN = '@'
HAYBALE = 1
EMPTY_SPACE_IN = '.'
EMPTY_SPACE = 0

def main():

    number_of_rows, number_of_columns = read_number_rows_columns(FILENAME)
    # print(f'number_of_rows: {number_of_rows}')
    # print(f'number_of_columns: {number_of_columns}')
    
    matrix = create_matrix(number_of_rows + 2, number_of_columns + 2, 0) # +2 for the frame of zeros around the values we look at.
    matrix = fill_matrix(FILENAME,matrix)
    result_matrix = create_matrix(number_of_rows + 2, number_of_columns + 2, 0) # +2 for the frame of zeros around the values we look at.
    result_matrix= fill_matrix(FILENAME,result_matrix)
    #print_matrix(matrix)

    score = 0
    last_turn = 17
    while last_turn > 0:
        last_turn = test_matrix(matrix, number_of_rows, number_of_columns, result_matrix)
        score += last_turn
        # print(f'Added {last_turn} points this turn')
        # print_matrix(matrix)
        # print('')
        # print_matrix(result_matrix)
        matrix = result_matrix

    print(score)

def read_number_rows_columns(filename):
    number_of_rows = 0
    number_of_columns = 0

    #Setting our numbers of columns and rows
    with open(FILENAME, 'r') as file:
            line = file.readline()
            number_of_rows += 1
            #print(line.rstrip())
            #print('row added')
            #print('')

            character = ''
            while character != '\n':
                character = file.read(1)
                number_of_columns += 1
            number_of_columns -= 1 #Need to remove one because the radbrytning took one
            number_of_rows += 1 #Need to add one row because the characters took one.
            #print('characters row')
            #print('row added')
            #print('')

            for line in file:
                number_of_rows += 1
                #print(line.rstrip())
                #print('row added')
                #print('')

    return number_of_rows, number_of_columns


def create_matrix(rows, columns, filling):
    matrix = []
    for row in range(rows):
        matrix.append([])
    for row in matrix:
        for column in range(columns):
            row.append(0)
    return matrix
        

def setVal(x, y, matrix, val):
    matrix[y-1][x-1] = val


def getVal(x, y, matrix):
    return matrix[y-1][x-1]


def print_matrix(matrix):
    for line in matrix:
        print(line)


def fill_matrix(filename,matrix):
    with open(filename, 'r') as file:
        y = 2
        for line in file:
            #print(line)

            x = 2
            i = 0
            character = '\n'
            while i < len(line):
                character = line[i]
                #print(character)
                if character == '@':
                    setVal(x,y,matrix,1)
                #print(character)
                x += 1
                i += 1
            y += 1

        return matrix


def test_matrix(matrix, number_of_rows, number_of_columns,result_matrix):
    score = 0
    for x in range(2,number_of_columns + 2):
        for y in range(2, number_of_rows + 2):
            #print(f'testing x: {x}, y: {y}')
            if getVal(x,y,matrix)==1:
                score += is_accesible(x,y,matrix,result_matrix)

    return score



def is_accesible(x,y,matrix,result_matrix):
    neighbors = 0
    neighbors += getVal(x-1,y-1,matrix)
    neighbors += getVal(x-1,y,matrix)
    neighbors += getVal(x,y-1,matrix)
    neighbors += getVal(x+1,y+1,matrix)
    neighbors += getVal(x+1,y,matrix)
    neighbors += getVal(x,y+1,matrix)
    neighbors += getVal(x+1,y-1,matrix)
    neighbors += getVal(x-1,y+1,matrix)
    #setVal(x,y,result_matrix, neighbors)
    if neighbors < 4:
        #print('returned a one')
        setVal(x,y,result_matrix, 0)
        return 1
    else:
        #print('returned a zero')
        return 0


if __name__=='__main__':
    main()

