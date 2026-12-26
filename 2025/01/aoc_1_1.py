FILENAME = "1_1_instructions.txt"
#FILENAME = "1_1_instructions_testcase.txt"


def main():
    current_number = 50
    number_of_zeros = 0
    with open(FILENAME, 'r') as file:
        lines_as_list = file.readlines()
        for line in lines_as_list:
            instruction_code = line.strip()
            current_number = find_next_number(current_number, instruction_code) #Instruction code is L34 for example.
            if current_number == 0:
                number_of_zeros += 1

    print(number_of_zeros)

    return 0


def find_next_number(current_number, instruction_code):

    if instruction_code[0] == "L":
        next_number = remove_number(current_number, instruction_code[1:])
    elif instruction_code[0] == "R":
        next_number = add_number(current_number, instruction_code[1:])
    else:
        print ("someting wrong")
        print (instruction_code)

    return next_number


def remove_number(current_number, number_to_remove):

    number_to_remove = int(number_to_remove)
    next_number = current_number - number_to_remove
    while next_number < 0:
        next_number += 100

    return next_number


def add_number(current_number, number_to_add):

    number_to_add = int(number_to_add)
    next_number = current_number + number_to_add
    while next_number > 99:
        next_number -= 100

    return next_number


if __name__=='__main__':
    main()

