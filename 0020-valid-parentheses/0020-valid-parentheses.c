bool isValid(char* s) {
    struct stack {
        int top;
        int size;
        char *arr;
    };

    int n = (int)strlen(s);

    struct stack *sp = (struct stack *)malloc(sizeof(*sp));
    if (sp == NULL) {
        return false;
    }

    sp->size = (n > 0) ? n : 1;
    sp->top = -1;
    sp->arr = (char *)malloc((size_t)sp->size * sizeof(char));
    if (sp->arr == NULL) {
        free(sp);
        return false;
    }

    bool valid = true;

    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == '(' || s[i] == '{' || s[i] == '[') {
            sp->top++;
            sp->arr[sp->top] = s[i];
        } else if (s[i] == '}' || s[i] == ')' || s[i] == ']') {
            if (sp->top == -1) {
                valid = false;
                break;
            }
            char topChar = sp->arr[sp->top];
            if ((s[i] == ')' && topChar != '(') ||
                (s[i] == '}' && topChar != '{') ||
                (s[i] == ']' && topChar != '[')) {
                valid = false;
                break;
            }
            sp->top--;
        }
    }

    if (sp->top != -1) {
        valid = false;
    }

    free(sp->arr);
    free(sp);
    return valid;
}