import cs50


def main():

    number = cs50.get_int("what is the number? ")
    if ((checksum(number) % 10) == 0):
        if (int(str(number)[0:2]) == 34 or int(str(number)[0:2]) == 37) and len(str(number)) == 15:
            print("AMEX")
        elif int(str(number)[0:2]) <= 55 and int(str(number)[0:2]) >= 51 and len(str(number)) == 16:
            print("MASTERCARD")
        elif int(str(number)[0]) == 4 and (len(str(number)) == 13 or len(str(number)) == 16):
            print("VISA")
        else:7
            print("INVALID")
    else:
        print("INVALID")


def checksum(number):
    counter = 1
    total = 0
    for i in range(len(str(number)) - 1, -1, -1):
        l = str(number)[i]
        counter += 1
        if counter % 2 != 0:
            x = str(int(l) * 2)
            if int(x) > 9:
                total += int(x[0])
                total += int(x[1])
            else:
                total += int(x)
        else:
            total += int(l)
    return total


main()
