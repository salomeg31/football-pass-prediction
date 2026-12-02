import math 

def distance_euclidienne (x1: float, y1: float, x2: float, y2: float) -> float:
    ecart_x = x1-x2
    ecart_y = y1-y2
    return math.sqrt((ecart_x)**2 + (ecart_y)**2)

def distance_horizontal (x1: float, x2: float) -> float:
    ecart_x = x1-x2
    return max(-ecart_x,ecart_x)