import numpy as np
from scipy.sparse import csr_matrix

values = np.array([4, -1, 2, -1, 4, -1, -1, 4, -1, 3, -1, 4, -1, -1, 4, -1, 2, 2, -1, 4, -1, -1, 4, -1, 3, -1, 4, -1, -1, 4, -1, 2, -1, 4, -1, -1, 4])
col_idx = np.array([0, 1, 5, 0, 1, 2, 1, 2, 3, 8, 2, 3, 4, 3, 4, 5, 10, 0, 4, 5, 6, 6, 7, 8, 2, 7, 8, 9, 8, 9, 10, 4, 9, 10, 11, 10, 11])
row_ptr = np.array([0, 3, 6, 10, 13, 17, 21, 21, 24, 28, 31, 35, 37])
x = np.array([[1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12]]).T


A = csr_matrix((values, col_idx, row_ptr), shape = (12, 12))
y = A.dot(x)

print(y)
