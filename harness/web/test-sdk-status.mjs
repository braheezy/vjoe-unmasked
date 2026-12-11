import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import vm from 'node:vm';
const source = readFileSync(new URL('./sdk-status.js', import.meta.url), 'utf8');
const {sdkJobs, sdkStatus} = await import(`data:text/javascript;base64,${Buffer.from(source).toString('base64')}`);
const importing = {id:'import',kind:'donor',status:'running',options:{unit:null,mode:'verified_import'},
  pipeline:{stage:'waiting for SDK integration lock or overlapping target',matched:23,reason:'another integrator owns the lock'}};
const scanning = {id:'scan',kind:'donor',status:'running',options:{unit:null,mode:'scan',discovery:true},
  pipeline:{sdk_scan:{completed_recipes:10,total_recipes:12}}};
assert.equal(sdkJobs([scanning,importing]).importing.id,'import');
assert.equal(sdkJobs([scanning,importing]).scan.id,'scan');
assert.match(sdkStatus(importing),/23 byte-exact.*Waiting.*Continues automatically/s);
assert.match(sdkStatus(scanning),/10 \/ 12 compiler recipes checked/);
assert.match(sdkStatus(scanning),/imports are a separate step/);
assert.equal(sdkJobs([{...scanning,status:'completed'}]).scan,undefined);

// Exercise the real module-button and click-handler code with lightweight DOM nodes.
const app = readFileSync(new URL('./app.js',import.meta.url),'utf8');
const nodes = new Map();const tabs=[];const actions=[];
function $(id) {
  if (!nodes.has(id)) nodes.set(id,{value:'import',dataset:{},innerHTML:'',handlers:{},
    querySelector:()=>({}),dispatchEvent(){},showModal(){this.open=true;},close(){},
    scrollIntoView(){this.scrolled=true;},addEventListener(name,fn){this.handlers[name]=fn;}});
  return nodes.get(id);
}
const context=vm.createContext({$,sdkJobs,sdkStatus,escape:s=>String(s),Event:class{},
  state:{runs:[scanning,importing],donor:{available:true,units:['dolphin/os_exi'],discovery_units:['dolphin/os_exi']}},
  selectedUnit:'dolphin/os_exi',selectedRun:'',batchUnavailable:()=>false,
  setTab:t=>tabs.push(t),action:async (...args)=>{actions.push(args);return {id:'new-scan'};}});
vm.runInContext(app.slice(app.indexOf('async function openSDKReport('),app.indexOf('function queuedBatches()')),context);
vm.runInContext(app.slice(app.indexOf("$('donor-map-unit').addEventListener"),app.indexOf("$('close-unit-picker').addEventListener")),context);
vm.runInContext('renderDonor()',context);
assert.equal($('donor-map-unit').disabled,false,'global imports must be navigable from a module');
assert.equal($('donor-map-unit').textContent,'View SDK import');
assert.equal($('scan-sdk-all').disabled,false,'running scans must remain navigable');
assert.equal($('scan-sdk-all').textContent,'View SDK scan');
vm.runInContext('openDonor()',context);
assert.equal(context.selectedRun,'import');assert.equal(tabs.at(-1),'runs');
await $('scan-sdk-all').handlers.click();
assert.equal(context.selectedRun,'scan');assert.equal(actions.length,0,'viewing a scan must not launch another scan');
$('import-verified-sdk').dataset.viewRun='import';
await $('import-verified-sdk').handlers.click();
assert.equal(context.selectedRun,'import');assert.equal(actions.length,0);
context.state.runs=[scanning];vm.runInContext('renderDonor();openDonor()',context);
assert.equal(context.selectedRun,'scan');assert.equal($('donor-map-unit').textContent,'View SDK scan');
context.state.runs=[];vm.runInContext('renderDonor();openDonor()',context);
assert.equal($('donor-map-unit').textContent,'Reuse donor source');
assert.equal($('donor-dialog').open,true);
await $('scan-sdk-all').handlers.click();
assert.equal(actions.length,1);assert.equal(actions[0][1].mode,'scan');
console.log('SDK global-job navigation, concurrent scan/import status, and no-duplicate clicks passed.');
const runtime={...scanning,id:'runtime',options:{...scanning.options,unit:'runtime/msl',library_family:'runtime'}};
assert.equal(sdkJobs([runtime,scanning],'sdk').scan.id,'scan');
assert.equal(sdkJobs([runtime,scanning],'runtime').scan.id,'runtime');
assert.match(sdkStatus(runtime),/runtime\/MSL/);
context.state.donor.discovery_units.push('runtime/msl');
context.selectedUnit='runtime/msl';context.state.runs=[scanning];
vm.runInContext('renderDonor();openDonor()',context);
assert.equal($('donor-map-unit').textContent,'Scan runtime matches');
assert.equal($('donor-title').textContent,'Find matching runtime/MSL source');
context.state.runs=[runtime,scanning];vm.runInContext('renderDonor();openDonor()',context);
assert.equal(context.selectedRun,'runtime');
assert.equal($('scan-sdk-all').textContent,'View SDK scan');
// A dedicated session in another module must not disable this module's group action.
context.connected=true;context.selectedUnit='redhot/movie';
context.state.functions=[{unit:'redhot/movie',name:'Target',status:'blocked',in_inventory:true,compiler:'prodg'}];
context.state.runs=[{kind:'focused',status:'running',options:{unit:'game/other'}}];
vm.runInContext(app.slice(app.indexOf('function blockedTargets('),app.indexOf('let researchUnit =')),context);
vm.runInContext('renderGroupAction()',context);
assert.equal($('unblock-unit').disabled,false);
assert.match($('unblock-unit').textContent,/Unblock 1/);
context.state.runs=[{kind:'focused',status:'running',options:{unit:'redhot/movie'}}];
vm.runInContext('renderGroupAction()',context);
assert.equal($('unblock-unit').textContent,'View dedicated session');

context.state.runs=[scanning];context.selectedUnit='runtime/msl';
vm.runInContext("openDonor('dolphin/os_exi')",context);
assert.equal($('donor-scope').textContent,'dolphin/os_exi');
assert.equal($('donor-mode').value,'import','report action opens import options even during discovery');
await vm.runInContext("openSDKReport('scan')",context);
assert.equal($('donor-report').open,true);
assert.equal($('view-runs').scrolled,true);
