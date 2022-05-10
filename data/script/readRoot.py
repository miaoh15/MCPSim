import ROOT as rt
from matplotlib import projections
import matplotlib.pyplot as plt
from mpl_toolkits.mplot3d import axes3d
import numpy as np

if __name__ == "__main__":
    root_file = rt.TFile("../../build/myroot.root", "READ")
    tree1 = root_file.Get("tree1")
    nEntries = tree1.GetEntries()
    pos = np.zeros((nEntries, 3))
    normal = np.zeros((nEntries, 3))
    for i in range(0, nEntries):
        tree1.GetEntry(i)
        pos[i] = tree1.posX, tree1.posY, tree1.posZ
        normal[i] = tree1.normalX, tree1.normalY, tree1.normalZ

    normal = normal / 2
    fig = plt.figure()
    ax = fig.gca(projection="3d")
    ax.set_xlim(-0.2, 0.2)
    ax.set_ylim(-0.2, 0.2)
    ax.set_zlim(-0.2, 0.2)
    ax.quiver(pos[:, 0], pos[:, 1], pos[:, 2], normal[:, 0], normal[:, 1], normal[:, 2])
    plt.show()


