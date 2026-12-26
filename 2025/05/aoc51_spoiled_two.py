#FILENAME_ONE = 'fresh_ranges_testcase.txt'
#FILENAME_TWO = 'food_to_test_testcase.txt'

FILENAME_ONE = 'fresh_ranges.txt'
FILENAME_TWO = 'food_to_test.txt'

#First attempt broke python
#Scnd attempt 635

def main():

    fresh_list = create_fresh_list(FILENAME_ONE)
    #print(fresh_list)
    okayed_list = []

    with open(FILENAME_TWO, 'r') as file:
        for line in file:
            test_id = int(line)
            for start_value, end_value in fresh_list:
                if (test_id >= start_value) and (test_id <= end_value):
                    okayed_list.append(test_id)
                    break

    #print(okayed_list)
    print(len(okayed_list))



def read_range(line):

    start_value = ''
    end_value = ''
    character = ''
    #print('starting readrange')

    #We start by building the start_value
    i = 0
    while character != '-':
        character = line[i]
        if character != '-':
            start_value += character
        i += 1
        #print(character)

    #print('starting scnd range')

    #Last character was -, so now we start building the end_value
    while character not in [',','!','\n',' ']:
        character = line[i]
        if character not in [',','!','\n', ' ']:
            end_value += character
        i += 1
    #print('exited scnd range')

    return int(start_value), int(end_value)


def create_fresh_list(filename):

    return_list = []
    with open(filename, 'r') as file:
        for line in file:
            #line = line.strip()
            start_value, end_value, = read_range(line)
            return_list.append( (start_value, end_value) )

        return return_list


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

