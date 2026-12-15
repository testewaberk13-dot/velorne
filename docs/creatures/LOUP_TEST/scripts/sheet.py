import sys,cv2,numpy as np
ims=[cv2.imread(f) for f in sys.argv[2:]]; h=min(i.shape[0] for i in ims)
cv2.imwrite(sys.argv[1],np.hstack([cv2.resize(i,(int(i.shape[1]*h/i.shape[0]),h)) for i in ims]))
