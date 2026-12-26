FILENAME = 'id_file.txt'
#FILENAME = 'id_file_testcase.txt'
# First try: 44486507958, to low
#missing an ealy 99 in the first try
# second try: 44487518055

def main():

    doubles = []
    with open(FILENAME, 'r') as file:
    #start an outer loop until the whole file has been read
        keep_going = True
        while keep_going:
            start_value, end_value, keep_going = read_range(file, keep_going)
            #print(f'start_value: {start_value}, end_value: {end_value}')
            number_of_decibits_start_value = num_decibits(start_value)
            number_of_decibits_end_value = num_decibits(end_value)
            if number_of_decibits_start_value == number_of_decibits_end_value:
                if number_of_decibits_start_value % 2 == 0: #Even
                    doubles = range_test(start_value, end_value, doubles)
            elif number_of_decibits_start_value % 2 == 0:
                #we now need the end_value
                end_value = make_a_niner(number_of_decibits_start_value)
                doubles = range_test(start_value,end_value, doubles)
            elif number_of_decibits_end_value % 2 == 0:
                #we now need the start_value
                start_value = make_a_oner(number_of_decibits_end_value)
                doubles = range_test(start_value,end_value, doubles)
            else:
                print("someting wrong")

    sum = 0
    for dbl in doubles:
        sum += dbl



    #print(doubles)
    print(sum)

    return


def read_range(file, keep_going):

    start_value = ''
    end_value = ''
    character = ''

    #We start by building the start_value
    while character != '-':
        character = file.read(1)
        if character != '-':
            start_value += character

    #Last character was -, so now we start building the end_value
    while character not in [',','!']:
        character = file.read(1)
        if character not in [',','!']:
            end_value += character

    if character == "!":
        keep_going = False

    return int(start_value), int(end_value), keep_going


def num_decibits(integer_in):

    integer_in = str(integer_in)
    number_of_decibits = len(integer_in)

    return number_of_decibits


def range_test(start_value, end_value, doubles):

    ####This function can be heavily optimized
    #print(f'start_value: {start_value}, end_value: {end_value}')
    list_of_numbers = range(start_value, end_value + 1)
    #print(list(list_of_numbers))
    for number in list_of_numbers:
        doubles = number_check(number, doubles)

    return doubles


def number_check(number, doubles):

    number = str(number)
    half_length = (len(number))/2
    half_length = int(half_length)
    #print(half_length)
    #print( number[1:] )
    if number[:half_length] == number[half_length:]:
        number = int(number)
        doubles.append(number)
        #print(f'appended number: {number}')

    return doubles


def make_a_niner(number_of_decibits):
    niner_string = ''
    the_return = 0

    for bit in range(number_of_decibits):
        niner_string = niner_string + '9'
    the_return = int(niner_string)

    return the_return


def make_a_oner(number_of_decibits):
    oner_string = '1'
    the_return = 0

    for bit in range(number_of_decibits -1):
        oner_string = oner_string + '0'
    the_return = int(oner_string)

    return the_return


if __name__=='__main__':
    main()

