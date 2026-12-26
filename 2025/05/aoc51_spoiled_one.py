#FILENAME_ONE = 'fresh_ranges_testcase.txt'
#FILENAME_TWO = 'food_to_test_testcase.txt'

FILENAME_ONE = 'fresh_ranges.txt'
FILENAME_TWO = 'food_to_test.txt'


def main():

    fresh_food_set = create_fresh_set(FILENAME_ONE)
    #print(fresh_food_set)
    print('built first set')
    food_to_test_set = create_test_set(FILENAME_TWO)
    #print(food_to_test_set)
    print('built scnd set') 
    return_set = fresh_food_set & food_to_test_set
    print (return_set)
    print(len(return_set))


def read_range(line):

    start_value = ''
    end_value = ''
    character = ''
    print('starting readrange')

    #We start by building the start_value
    i = 0
    while character != '-':
        character = line[i]
        if character != '-':
            start_value += character
        i += 1

    print('starting scnd range')

    #Last character was -, so now we start building the end_value
    while character not in [',','!','\n',' ']:
        character = line[i]
        if character not in [',','!','\n', ' ']:
            end_value += character
        i += 1
    print('exited scnd range')

    return int(start_value), int(end_value)


def create_fresh_set(filename):

    return_set = set()
    with open(filename, 'r') as file:
        for line in file:
            start_value, end_value, = read_range(line)
            print(start_value)
            print(end_value)
            print(end_value - start_value)
            fresh_range = set(range(start_value, end_value + 1))
            print(fresh_range)
            return_set = return_set | fresh_range

        return return_set


def create_test_set(filename):

    food_to_test_list_strings = []
    food_to_test_list = []

    with open(filename, 'r') as file:
        food_to_test_list_strings = file.readlines()
    for item in food_to_test_list_strings:
        food_to_test_list.append( int(item) )
    food_to_test_set = set(food_to_test_list)

    return food_to_test_set


if __name__=='__main__':
    main()

