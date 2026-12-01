class_name SlotPresenter
extends RefCounted
## Mission M-02 : texte d'affichage d'un slot, sans noeud ni etat (testable seul).

static func slot_text(m: SummonSlotManager, slot_index: int) -> String:
	var n := slot_index + 1
	if m.is_slot_active(slot_index):
		return "Slot %d : %s" % [n, String(m.get_summon_id(slot_index))]
	var cd := m.cooldown_left(slot_index)
	if cd > 0.0:
		return "Slot %d : indisponible (%d s)" % [n, int(ceil(cd))]
	return "Slot %d : libre" % n
