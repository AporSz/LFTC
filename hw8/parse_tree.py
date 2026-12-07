class ParseTreeNode:
    def __init__(self, index, symbol, father_index, right_sibling_index=-1):
        self.index = index
        self.symbol = symbol
        self.father_index = father_index
        self.right_sibling_index = right_sibling_index


class ParseTree:
    def __init__(self, start_symbol):
        self.nodes = []
        self._expanded_nodes = set()
        self.nodes.append(ParseTreeNode(1, start_symbol, -1))

    def add_children(self, father_index, symbols):
        if father_index < 1 or father_index > len(self.nodes):
            raise IndexError(f"Unknown father node index: {father_index}")
        if father_index in self._expanded_nodes:
            raise ValueError(f"Node {father_index} has already been expanded")

        self._expanded_nodes.add(father_index)
        child_indices = []
        previous_child_index = -1

        for symbol in symbols:
            child_index = len(self.nodes) + 1
            child = ParseTreeNode(child_index, symbol, father_index)
            self.nodes.append(child)
            child_indices.append(child_index)

            if previous_child_index != -1:
                previous_child = self.nodes[previous_child_index - 1]
                previous_child.right_sibling_index = child_index

            previous_child_index = child_index

        return child_indices

    def to_table(self):
        table = []

        for node in self.nodes:
            table.append(
                (
                    node.index,
                    node.symbol,
                    node.father_index,
                    node.right_sibling_index,
                )
            )

        return table
