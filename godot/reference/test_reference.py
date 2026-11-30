import unittest
from summon_slots_reference import SummonSlotManager, slot_text
class T(unittest.TestCase):
    def setUp(self): self.m=SummonSlotManager()
    def test_starts_free(self): self.assertEqual(self.m.active_count(),0); self.assertTrue(self.m.can_summon())
    def test_fills_in_order(self): self.assertEqual(self.m.summon("a"),0); self.assertEqual(self.m.summon("b"),1)
    def test_third_refused(self):
        self.m.summon("a"); self.m.summon("b"); self.assertEqual(self.m.summon("c"),-1); self.assertEqual(self.m.active_count(),2)
    def test_empty_id(self): self.assertEqual(self.m.summon(""),-1)
    def test_blocked_until_60(self):
        self.m.summon("a"); self.m.summon("b"); self.assertTrue(self.m.kill(0)); self.assertFalse(self.m.can_summon())
        self.m.tick(59.9); self.assertFalse(self.m.can_summon()); self.m.tick(0.1); self.assertTrue(self.m.can_summon()); self.assertEqual(self.m.summon("c"),0)
    def test_other_stays(self):
        self.m.summon("a"); self.m.summon("b"); self.m.kill(0); self.assertTrue(self.m.is_slot_active(1)); self.assertEqual(self.m.get_summon_id(1),"b")
    def test_independent_cooldowns(self):
        self.m.summon("a"); self.m.summon("b"); self.m.kill(0); self.m.tick(30); self.m.kill(1); self.m.tick(30)
        self.assertEqual(self.m.first_available_slot(),0); self.assertAlmostEqual(self.m.cooldown_left(1),30.0,3); self.m.tick(30); self.assertEqual(self.m.cooldown_left(1),0.0)
    def test_free_slot_during_cooldown(self):
        self.m.summon("a"); self.m.kill(0); self.assertEqual(self.m.summon("b"),1)
    def test_kill_invalid(self):
        self.assertFalse(self.m.kill(0)); self.assertFalse(self.m.kill(5)); self.assertFalse(self.m.kill(-1))
    def test_nonpositive_tick(self):
        self.m.summon("a"); self.m.kill(0); self.m.tick(-5); self.m.tick(0); self.assertAlmostEqual(self.m.cooldown_left(0),60.0,3)
    def test_ready_once(self):
        self.m.summon("a"); self.m.kill(0); self.m.tick(60); self.m.tick(1); self.assertEqual(self.m.ready_events,1)
    def test_p_free(self): self.assertEqual(slot_text(self.m,0),"Slot 1 : libre")
    def test_p_active(self): self.m.summon("Chasseur"); self.assertEqual(slot_text(self.m,0),"Slot 1 : Chasseur")
    def test_p_rounds_up(self):
        self.m.summon("a"); self.m.kill(0); self.assertEqual(slot_text(self.m,0),"Slot 1 : indisponible (60 s)")
        self.m.tick(0.5); self.assertEqual(slot_text(self.m,0),"Slot 1 : indisponible (60 s)")
        self.m.tick(59.0); self.assertEqual(slot_text(self.m,0),"Slot 1 : indisponible (1 s)")
    def test_p_free_after_delay(self): self.m.summon("a"); self.m.kill(0); self.m.tick(60); self.assertEqual(slot_text(self.m,0),"Slot 1 : libre")
    def test_p_second_independent(self):
        self.m.summon("a"); self.m.summon("b"); self.m.kill(1)
        self.assertEqual(slot_text(self.m,0),"Slot 1 : a"); self.assertEqual(slot_text(self.m,1),"Slot 2 : indisponible (60 s)")
if __name__=="__main__": unittest.main()
