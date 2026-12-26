#FILENAME = 'battery_banks_testcase.txt'
FILENAME = 'battery_banks.txt'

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

            #First loop finds the highest decibit
            high1 = 0
            ind1 = 0
            for i in range(len(line_list)):
                num1 = int( line_list[i]  )
                #print(f'num1 we compare: {num1}, against highest: {high1}')
                if num1 > high1 and i < len(line_list) - 1:
                    high1 = num1
                    ind1 = i
                    #print(f'we save high: {high1}, as index: {ind1}')

            #Second loop finds the lowest decibit
            high2 = 0
            ind2 = 0
            i = ind1 + 1
            while i < len(line_list):
                num2 = int( line_list[i]  )
                #print(f'num2 we compare: {num2}, against highest: {high2}')
                if num2 > high2:
                    high2 = num2
                    #print(f'we save high: {high2}')
                i += 1
                
            #Now we put them together
            joltage_list.append( high1*10 + high2 )
            #print(high1*10 + high2)

        #print(joltage_list)
        sum = 0
        for joltage in joltage_list:
            sum += joltage
        print(sum)


if __name__=='__main__':
    main()

