FILENAME = 'id_file.txt'
#FILENAME = 'id_file_testcase.txt'
MAX_DECIBIT = 10

#We get 45 points if we accept a sequence of one digit as a sequence. have to try both.
#First try, no sequence of 1 decibit: 53481866137
#First try, yes sequence of 1 decibit: 53481866182

def main():

    elf_numbers = []
    with open(FILENAME, 'r') as file:
    #start an outer loop until the whole file has been read
        keep_going = True
        while keep_going:
            start_value, end_value, keep_going = read_range(file, keep_going)
            #print(f'start_value: {start_value}, end_value: {end_value}')
            for number in range(start_value, end_value + 1):
                test_number(number,elf_numbers)

    summa = 0
    for en in elf_numbers:
        summa += en
    #print(elf_numbers)
    print(summa)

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


def test_number(number,elf_numbers):
    number = str(number)
    decibits = num_decibits(number)

    if decibits == 1:
        elf_numbers.append(int(number))
        #print(number)

    elif decibits == 2:
        seq = number[0]
        if seq*2 == number:
            elf_numbers.append(int(number))

    elif decibits == 3:
        seq = number[0]
        if seq*3 == number:
            elf_numbers.append(int(number))

    elif decibits == 4:
        seq = number[0]
        if seq*4 == number:
            elf_numbers.append(int(number))
            return
        seq = number[:2]
        if seq*2 == number:
            elf_numbers.append(int(number))

    elif decibits == 5:
        seq = number[0]
        if seq*5 == number:
            elf_numbers.append(int(number))

    elif decibits == 6:
        seq = number[0]
        if seq*6 == number:
            elf_numbers.append(int(number))
            return
        seq = number[:2]
        if seq*3 == number:
            elf_numbers.append(int(number))
            return
        seq = number[:3]
        if seq*2 == number:
            elf_numbers.append(int(number))
            return

    elif decibits == 7:
        seq = number[0]
        if seq*7 == number:
            elf_numbers.append(int(number))

    elif decibits == 8:
        seq = number[0]
        if seq*8 == number:
            elf_numbers.append(int(number))
            return
        seq = number[:2]
        if seq*4 == number:
            elf_numbers.append(int(number))
            return
        seq = number[:4]
        if seq*2 == number:
            elf_numbers.append(int(number))
            return

    elif decibits == 9:
        seq = number[0]
        if seq*9 == number:
            elf_numbers.append(int(number))
            return
        seq = number[:3]
        if seq*3 == number:
            elf_numbers.append(int(number))
            return

    elif decibits == 10:
        seq = number[0]
        if seq*10 == number:
            elf_numbers.append(int(number))
            return
        seq = number[:2]
        if seq*5 == number:
            elf_numbers.append(int(number))
            return
        seq = number[:5]
        if seq*2 == number:
            elf_numbers.append(int(number))
            return
    else:
        print('someting rong')
        print(number)

    return


if __name__=='__main__':
    main()

