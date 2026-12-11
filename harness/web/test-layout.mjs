import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
const source = readFileSync(new URL('./layout.js', import.meta.url), 'utf8');
const {treemap, filterFunctions, filterUnits, formatBytes} = await import(`data:text/javascript;base64,${Buffer.from(source).toString('base64')}`);

const items = [{id:'a',value:60}, {id:'b',value:30}, {id:'c',value:10}, {id:'empty',value:0}];
const rects = treemap(items, 0, 0, 100, 60);
assert.equal(rects.length, 3);
for (const rectangle of rects) {
  assert.ok(rectangle.x >= 0 && rectangle.y >= 0);
  assert.ok(rectangle.x + rectangle.width <= 100.00001 && rectangle.y + rectangle.height <= 60.00001);
  assert.ok(Math.abs(rectangle.width * rectangle.height - rectangle.value * 60) < 0.001);
}
for (let a = 0; a < rects.length; a++) for (let b = a + 1; b < rects.length; b++) {
  const overlapX = Math.min(rects[a].x + rects[a].width, rects[b].x + rects[b].width) - Math.max(rects[a].x, rects[b].x);
  const overlapY = Math.min(rects[a].y + rects[a].height, rects[b].y + rects[b].height) - Math.max(rects[a].y, rects[b].y);
  assert.ok(overlapX < 0.00001 || overlapY < 0.00001);
}
assert.deepEqual(treemap([]), []);
const functions = [{name:'fn_a',unit:'movie',address:0x8000,size:8,status:'ready',in_inventory:true}, {name:'fn_b',unit:'unknown',address:0x9000,size:40,status:'unscaffolded',in_inventory:false}];
assert.equal(filterFunctions(functions, {}).length, 1);
assert.equal(filterFunctions(functions, {inventory:false,search:'0x9000'})[0].name, 'fn_b');
assert.equal(filterFunctions(functions, {status:'blocked'}).length, 0);
assert.equal(filterFunctions(functions, {inventory:false})[0].name, 'fn_b');
assert.equal(formatBytes(512), '512 B');
console.log('Treemap area, bounds, non-overlap, filtering, and byte formatting passed.');

// Retained assembly is handled, not blocked or deeper work, and can be found
// even with the default inventory-only checkbox enabled.
{
 const asm = {name:'asm_entry',unit:'runtime/test',address:0x80000000,size:4,status:'retained_asm',in_inventory:false,needs_deeper_work:false};
 assert.equal(filterFunctions([asm], {status:'retained_asm',inventory:true}).length,1);
 assert.equal(filterFunctions([asm], {status:'blocked',inventory:false}).length,0);
 assert.equal(filterUnits([{name:'runtime/test',retained_asm_functions:1}], {status:'retained_asm'}).length,1);
}
