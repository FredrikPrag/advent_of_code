#FILENAME = 'battery_banks_testcase.txt'
FILENAME = 'battery_banks.txt'
NUMBER_OF_DIGITS = 12
#first try: 169347417057382

def main():

    joltage_list = []

    with open(FILENAME, 'r') as file:

        for line in file:
            line = line.rstrip()
            #print(line)
            line_list = []
            for i in range( len(line) ):
                line_list.append( line[i] )
            #print(line_list)

            line_sum = 0
            index = 1 #its the start-point from where the number_finder can only take from the right, furthest to the left is 1.
            for digit in range(NUMBER_OF_DIGITS, 0, -1): #Goes from numberofdigits to 1
                coeff, index = find_number(line_list, index, digit)
                index += 1 #So next one is to the right
                line_sum += scientific_not(coeff, digit-1)
            joltage_list.append(line_sum)
            
    # print(joltage_list)
    final_joltage = 0
    for jolt in joltage_list:
        final_joltage += jolt
    print(final_joltage)


def find_number(integer_list_in, index_in, digit_in):
    min_index = index_in
    max_index = len(integer_list_in) - (digit_in - 1)
    #print(min_index)
    #print(max_index)
    
    high = 0
    index = min_index
    for i in range(min_index,max_index + 1): ###### +1 because python range-function
        number = integer_list_in[i-1] ### -1 because of python indexing
        number = int(number)
        #print(f'the index we look at: {i}')
        #print(f'the number correspoding to that index: {number}')
        if number > high:
            high = number
            index = i

    return high, index


def scientific_not(coeff, power):
    for i in range(power):
        coeff *= 10

    return coeff


if __name__=='__main__':
    main()

