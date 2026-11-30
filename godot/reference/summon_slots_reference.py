"""Modele de reference Python de M-01/M-02 (meme logique que le GDScript)."""
import math
MAX_SLOTS=2
RESPAWN_DELAY_SEC=60.0
EPSILON=1e-6
class SummonSlotManager:
    def __init__(self):
        self.ids=[""]*MAX_SLOTS; self.cd=[0.0]*MAX_SLOTS; self.ready_events=0
    def _valid(self,i): return 0<=i<MAX_SLOTS
    def is_slot_active(self,i): return self._valid(i) and self.ids[i]!=""
    def get_summon_id(self,i): return self.ids[i] if self._valid(i) else ""
    def cooldown_left(self,i): return self.cd[i] if self._valid(i) else 0.0
    def active_count(self): return sum(1 for x in self.ids if x)
    def first_available_slot(self):
        for i in range(MAX_SLOTS):
            if self.ids[i]=="" and self.cd[i]<=0.0: return i
        return -1
    def can_summon(self): return self.first_available_slot()!=-1
    def summon(self,sid):
        if sid=="": return -1
        s=self.first_available_slot()
        if s==-1: return -1
        self.ids[s]=sid; return s
    def kill(self,i):
        if not self.is_slot_active(i): return False
        self.ids[i]=""; self.cd[i]=RESPAWN_DELAY_SEC; return True
    def tick(self,d):
        if d<=0: return
        for i in range(MAX_SLOTS):
            if self.cd[i]>0:
                self.cd[i]-=d
                if self.cd[i]<=EPSILON:
                    self.cd[i]=0.0; self.ready_events+=1
def slot_text(m,i):
    n=i+1
    if m.is_slot_active(i): return f"Slot {n} : {m.get_summon_id(i)}"
    cd=m.cooldown_left(i)
    if cd>0.0: return f"Slot {n} : indisponible ({int(math.ceil(cd))} s)"
    return f"Slot {n} : libre"
