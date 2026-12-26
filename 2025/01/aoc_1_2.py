FILENAME = "1_1_instructions.txt"
#FILENAME = "1_1_instructions_testcase.txt"


def main():
    current_number = 50
    number_of_zeros = 0
    last_turn = 'x'

    with open(FILENAME, 'r') as file:
        lines_as_list = file.readlines()
        for line in lines_as_list:
            instruction_code = line.strip()
            current_number, number_of_zeros, last_turn = find_next_number(current_number, instruction_code, number_of_zeros, last_turn) #Instruction code is L34 for example.
            if current_number == 0:
                number_of_zeros += 1
                # print("added a zero since we ended on a zero")

    print(number_of_zeros)

    return


def find_next_number(current_number, instruction_code, number_of_zeros, last_turn):

    # print(f"\n Old number is {current_number}. New instruction is {instruction_code}")
    if (instruction_code[0] == "L") and (current_number != 0):
        next_number, number_of_zeros = remove_number(current_number, instruction_code[1:], number_of_zeros, last_turn)
    elif (instruction_code[0] == "L") and (current_number == 0):
        next_number, number_of_zeros = remove_number(current_number, instruction_code[1:], number_of_zeros, last_turn)
        number_of_zeros -= 1
    elif instruction_code[0] == "R":
        next_number, number_of_zeros = add_number(current_number, instruction_code[1:], number_of_zeros, last_turn)
    else:
        print ("someting wrong")
        print (instruction_code)
    last_turn = instruction_code[0] #Saves it for next turn.

    return next_number, number_of_zeros, last_turn


def remove_number(current_number, number_to_remove, number_of_zeros, last_turn):

    number_to_remove = int(number_to_remove)
    next_number = current_number - number_to_remove
    while next_number < 0:
        next_number += 100
        number_of_zeros += 1

    return next_number, number_of_zeros


def add_number(current_number, number_to_add, number_of_zeros, last_turn):

    number_to_add = int(number_to_add)
    next_number = current_number + number_to_add
    while (next_number > 99):
        next_number -= 100
        number_of_zeros += 1
    if next_number == 0:
        number_of_zeros -= 1

    return next_number, number_of_zeros


if __name__=='__main__':
    main()

