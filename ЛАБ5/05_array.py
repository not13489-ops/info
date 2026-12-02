N = 5


def process(arr):
    minimum = min(arr)
    return [x * minimum for x in arr]


def main():
    a = list(map(int, input().split()))
    b = list(map(int, input().split()))

    print("Исходный A:", *a)
    print("Исходный B:", *b)

    print("Преобразованный A:", *process(a))
    print("Преобразованный B:", *process(b))


main()
