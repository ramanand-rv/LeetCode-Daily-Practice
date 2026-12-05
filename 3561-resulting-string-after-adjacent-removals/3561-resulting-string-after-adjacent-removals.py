class Solution:
    def resultingString(self, s: str) -> str:
        stack = []

        # Helper function to check if characters are consecutive
        def are_consecutive(a: str, b: str) -> bool:
            diff = abs(ord(a) - ord(b))
            # 1 for normal neighbors, 25 for 'a' and 'z'
            return diff == 1 or diff == 25

        for c in s:
            # If stack is not empty and top cancels with current char
            if stack and are_consecutive(stack[-1], c):
                stack.pop()  # Cancel the pair
            else:
                stack.append(c)  # Add to stack

        return "".join(stack)
