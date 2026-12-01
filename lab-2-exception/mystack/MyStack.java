public class MyStack {
    private int counter;
    private Object[] stack;

    public MyStack(int size) {
        try {
            stack = new Object[size];
            counter = -1;
        } catch (NegativeArraySizeException noEle) {
            // negative size makes no sense for a stack so just pass it to the caller
            throw noEle;
        }
    }

    /**
     * @return number of elements on MyStack.
     */
    public int getCounter() {
        return counter + 1;
    }

    /**
     * @return String representation of the Object
     */
    public String toString() {
        String s = new String();
        try {
            // counter is the index of the top element, so go up to it (inclusive)
            for (int i = 0; i <= counter; i++) {
                s = s.concat(stack[i] + ";;");
            }
        } catch (NullPointerException nptr) {
            throw nptr;
        } catch (ArrayIndexOutOfBoundsException outBound) {
            // shouldn't happen anymore since addElement keeps counter in range
            throw outBound;
        }
        return s;
    }

    /**
     * This method is used to add an object on the MyStack.
     *
     * @param p the object to put on the MyStack
     */
    public void addElement(Object p) {
        try {
            counter++;
            stack[counter] = p;
        } catch (NullPointerException nptr) {
            counter--;
            throw nptr;
        } catch (ArrayIndexOutOfBoundsException outBound) {
             // this was the bug: counter was already increased when the array was full,
            // so getCounter() was wrong and toString() crashed. undo it before rethrowing
            counter--;
            throw outBound;
        }
        ;
    }

    /**
     * This method is used to resize the MyStack. It is useful if <i>addElement</i>
     * returns an <i>ArrayIndexOutOfBoundsException</i>.
     */
    public void resizeStack() {
        try {
            // grow by 3 and copy the old elements over, counter stays the same
            int newSize = stack.length + 3;
            Object[] newStack = new Object[newSize];
            System.arraycopy(stack, 0, newStack, 0, stack.length);
            stack = newStack;
        } catch (NegativeArraySizeException noEle) {
            throw noEle;
        } catch (NullPointerException nptr) {
            throw nptr;
        } catch (ArrayIndexOutOfBoundsException outBound) {
            throw outBound;
        }
    }

    // small helper so main doesn't repeat the same two prints every time
    private static void printStack(String step, MyStack s) {
        System.out.println(step + " -> count: " + s.getCounter() + ", content: " + s);
    }

 public static void main(String[] args) {
        // capacity 2 on purpose, so the third add runs out of space
        MyStack stack = new MyStack(2);

        stack.addElement("A");
        printStack("add A", stack);

        stack.addElement("B");
        printStack("add B", stack);

        // stack is full here, this should throw
        try {
            stack.addElement("C");
            printStack("add C", stack);
        } catch (ArrayIndexOutOfBoundsException e) {
            System.out.println("Error Occurred - " + e);
            // before the fix this printed count 3 and toString() crashed
            printStack("after failed add", stack);
            stack.resizeStack();
        }

        // after resizing there is room again, and no extra null in between
        stack.addElement("C");
        printStack("add C after resize", stack);
    }

}
