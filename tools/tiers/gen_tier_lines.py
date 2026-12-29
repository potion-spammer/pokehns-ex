#!/usr/bin/env python3
"""One-shot: adds a short in-character line before every Elite Four / champion fight once tier 2 or tier 3 is active.
Writes data/scripts/elite_tier_lines.inc and inserts `call EliteTier_<KEY>` before each fight. Skips files already patched."""
import os, re, textwrap
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
D = lambda *a: os.path.join(ROOT, *a)

# key -> (name prefix or "", tier 2 line, tier 3 line)
LINES = {
 "WILL": ("WILL: ", "My psychic power has grown since our last bout. I have seen how this battle ends. I intend to change it.", "I have foreseen a thousand versions of this fight. In most of them you win. Let us see about the rest."),
 "KOGA": ("KOGA: ", "Fwahaha! A ninja never stops training. My poison is subtler and my traps are deadlier than before.", "Every trap, every poison, every secret I have learned is laid out in this room. Find the way through!"),
 "BRUNO": ("BRUNO: ", "Hoohah! I have trained my body and my POKéMON beyond limits. Now I will test you again!", "Hoohah! No rest! No limits! This is what peak strength feels like. Come at me with everything!"),
 "KAREN": ("KAREN: ", "Our bond has only deepened since we last met. Do you think yours has kept pace?", "I have spent a lifetime listening to my POKéMON. Now show me what yours have to say."),
 "LANCE": ("LANCE: ", "A DRAGON master never stops climbing. My DRAGONITE and I have trained for this day.", "Dragons gather where there is great strength. Show me the power that has called them to you."),
 "BLUE": ("BLUE: ", "Don't think I've been sitting around. Every rematch, I get stronger. Smell ya later? Not this time.", "I have been training like crazy! I want to beat the best, and right now that's you. Don't hold back!"),
 "PARTNER": ("", "I have been training harder than ever. I want to show you how far I have come.", "I know every one of your moves by now, and you know mine. So let us give everything we have."),
 "HERO": ("", "I have traveled everywhere since we first met. My team is the best it has ever been!", "All those years, all those battles, all led to this moment. Let us make it the best one yet!"),
 "SIDNEY": ("SIDNEY: ", "Yeah! You're back! I have been practicing for a rematch. Hope you're ready for a real fight!", "I want to have fun and I want to win. Mostly win. Come on, give me everything you've got!"),
 "PHOEBE": ("PHOEBE: ", "Ahahaha! The spirits have been telling me about you. They say your team is stronger now.", "The spirits are restless tonight. They want to see a battle that will be remembered."),
 "GLACIA": ("GLACIA: ", "I have traveled to the coldest places to train. Few things there stood up to me. Will you?", "The cold sharpens everything: the mind, the blade, the will. Let me see if yours can survive it."),
 "DRAKE": ("DRAKE: ", "I have spent my days with my DRAGON POKéMON, learning what they have to teach me.", "A true DRAGON TAMER is measured by the strength of the bond. Mine is unbreakable. Is yours?"),
 "WALLACE": ("WALLACE: ", "Ah, the sea has missed you. My team and I have practiced a new routine. Please, enjoy it!", "My art has reached new heights. Allow me to present it, and to see you answer it in kind."),
 "STEVEN": ("STEVEN: ", "Wonderful! I have found some remarkable stones, and my team has grown to match them.", "I have studied rare stones across the world and the bonds that shape them. Let us put them to the test."),
 "EXRIVAL": ("", "I have been training since the last time we battled. I won't lose to you again.", "I have thought about every battle we have ever had. This time, I'm ready."),
 "AGATHA": ("AGATHA: ", "Hee hee. My bones may creak, but my POKéMON are livelier than ever. Let's see if you can keep up.", "Age is just a number, child. Experience is what wins battles. Care to learn something?"),
 "LORELEI": ("LORELEI: ", "I have been practicing every day. My ICE-type POKéMON will not melt under pressure.", "The ice grows thicker every year. I wonder if you can break through it."),
}

def fmt(prefix, text):
    paras = [prefix + text]
    out = []
    for p in paras:
        lines = textwrap.wrap(p, 34)
        s = []
        for i, l in enumerate(lines):
            end = "\\n" if i == 0 else "\\l"
            if i == len(lines) - 1:
                end = ""
            s.append(f'\t.string "{l}{end}"')
        out.append("\n".join(s))
    body = "\n".join(out)
    # last string gets the terminator
    body = body[:-1] + '$"'
    return body

PREFIX_KEYS = [("TRAINER_SWAP_AGATHA", "AGATHA"), ("TRAINER_SWAP_LORELEI", "LORELEI"), ("TRAINER_WILL", "WILL"),
               ("TRAINER_KOGA", "KOGA"), ("TRAINER_BRUNO", "BRUNO"), ("TRAINER_KAREN", "KAREN"), ("TRAINER_LANCE", "LANCE"),
               ("TRAINER_BLUE", "BLUE"), ("TRAINER_PARTNER_CHAMPION", "PARTNER"), ("TRAINER_CHAMPION_GOLD", "HERO"),
               ("TRAINER_CHAMPION_KRIS", "HERO"), ("TRAINER_SIDNEY", "SIDNEY"), ("TRAINER_PHOEBE", "PHOEBE"),
               ("TRAINER_GLACIA", "GLACIA"), ("TRAINER_DRAKE", "DRAKE"), ("TRAINER_WALLACE", "WALLACE"),
               ("TRAINER_STEVEN", "STEVEN"), ("TRAINER_EX_RIVAL", "EXRIVAL")]

def key_of(const):
    for pre, k in PREFIX_KEYS:
        if const.startswith(pre):
            return k
    return None

FILES = ["data/scripts/elite_swap.inc", "data/maps/PokemonLeague_WillsRoom_hns/scripts.inc",
         "data/maps/PokemonLeague_KogasRoom_hns/scripts.inc", "data/maps/PokemonLeague_BrunosRoom_hns/scripts.inc",
         "data/maps/PokemonLeague_ChampionsRoom_hns/scripts.inc", "data/maps/EverGrandeCity_ChampionsRoom/scripts.inc"]
pat = re.compile(r"^([ \t]+)(trainerbattle_no_intro (TRAINER_\w+),.*)$", re.M)
used = set()
for f in FILES:
    p = D(f)
    s = open(p, encoding="utf-8").read()
    if "call EliteTier_" in s:
        print("already patched:", f)
        continue
    def rep(m):
        k = key_of(m.group(3))
        if k is None:
            print("no key for", m.group(3), "in", f)
            return m.group(0)
        used.add(k)
        return f"{m.group(1)}call EliteTier_{k}\n{m.group(0)}"
    s = pat.sub(rep, s)
    open(p, "w", encoding="utf-8").write(s)
out = ["@ Tier 2 / tier 3 lines before Elite Four and champion fights (generated by tools/tiers/gen_tier_lines.py).\n\n"]
for k in sorted(used):
    pre, t2, t3 = LINES[k]
    out.append(f"EliteTier_{k}::\n\tgoto_if_set FLAG_TIER3_ACTIVE, EliteTier_{k}_T3\n\tgoto_if_set FLAG_TIER2_ACTIVE, EliteTier_{k}_T2\n\treturn\n\n")
    out.append(f"EliteTier_{k}_T2::\n\tmsgbox EliteTier_{k}_Text2, MSGBOX_DEFAULT\n\treturn\n\nEliteTier_{k}_T3::\n\tmsgbox EliteTier_{k}_Text3, MSGBOX_DEFAULT\n\treturn\n\n")
    out.append(f"EliteTier_{k}_Text2:\n{fmt(pre, t2)}\n\nEliteTier_{k}_Text3:\n{fmt(pre, t3)}\n\n")
if used:
    open(D("data/scripts/elite_tier_lines.inc"), "w", encoding="utf-8").write("".join(out))
print(sorted(used))
