# vjoe-unmasked

A byte-matching decompilation of [Viewtiful Joe](https://en.wikipedia.org/wiki/Viewtiful_Joe).

## status

~99% of the original code is in C. 200 functions or so still assembly.

You can see a small dashboard here:

## approach and why

The decompilation was done entirely with LLMs so if that ain't your style, I understand.

I enjoyed this game a lot when it came out and niche enough that no one had already started a decompilation of it, but I'm not here on a mystical quest to understand how it worked (though that is a nice benefit). This was more of an exploration of and learning project for me on building a project with a lot of meat for my tokens to chew.

Turning one set of symbols into enough set of symbols with 100% binary compatibility has such well-defined goals that it let me focus a lot on the factory itself. Over 5000 of the decomped functions were done by pressing the "decomp pleeeease" button and letting it burn. This was still a lengthly process and it was impressive to watch the thing burn through a week's worth of $100 Codex subscription in a day. I don't think it was the most optimized factoryy, but I also think byte matching decompilation is complicated. This went through, I think, two upgrades in frontier models, all Codex, and Astra 6.3 seemed necessary at the end here to finish off the most resistant functions.

## usage

There is no game code or data in this repo. Using your copy of the game, a new binary is made, but with the C code (and some assembly blobs) in this repo, to create a binary that matches the original game, down to the last bit.

```bash
# TODO
```
