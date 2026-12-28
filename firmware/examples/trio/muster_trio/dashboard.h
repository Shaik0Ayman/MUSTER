// SPDX-License-Identifier: GPL-3.0-only
// dashboard.h - the page the lead serves at http://192.168.4.1/ . One
// self-contained file: no CDN, no fonts, no libraries, because the lead's access
// point has no internet. It polls /api/state twice a second and keeps the
// history of each board in the browser, so the lead holds none.
// tools/trio_mock.py serves this exact page with simulated data for previewing.
#pragma once
#include <pgmspace.h>

const char TRIO_DASH_HTML[] PROGMEM = R"TRIOHTML(<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Muster trio</title>
<link rel="icon" href="data:,">
<style>
:root{
  color-scheme: light;
  --bg:#f4f3f0; --surface:#fcfcfb; --line:#e3e1db; --track:#ece9e2;
  --text:#0b0b0b; --text2:#52514e; --muted:#66645e;
  --b0:#2a78d6; --b1:#eb6834; --b2:#1baf7a; --b3:#eda100;
  --good:#0a850a; --warn:#9a6200; --bad:#c93434;
}
@media (prefers-color-scheme: dark){
  :root:not([data-theme="light"]){
    color-scheme: dark;
    --bg:#111110; --surface:#1a1a19; --line:#2c2c2a; --track:#2a2a28;
    --text:#f0efec; --text2:#c3c2b7; --muted:#8d8c85;
    --b0:#3987e5; --b1:#d95926; --b2:#199e70; --b3:#c98500;
    --good:#3fc13f; --warn:#fab219; --bad:#f06a6a;
  }
}
:root[data-theme="dark"]{
  color-scheme: dark;
  --bg:#111110; --surface:#1a1a19; --line:#2c2c2a; --track:#2a2a28;
  --text:#f0efec; --text2:#c3c2b7; --muted:#8d8c85;
  --b0:#3987e5; --b1:#d95926; --b2:#199e70; --b3:#c98500;
  --good:#3fc13f; --warn:#fab219; --bad:#f06a6a;
}
*{box-sizing:border-box}
:focus-visible{outline:2px solid var(--b0);outline-offset:2px}
body{margin:0;background:var(--bg);color:var(--text);font:15px/1.45 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif}
main{max-width:1180px;margin:0 auto;padding:20px 16px 40px}
header{display:flex;flex-wrap:wrap;gap:8px 16px;align-items:center;justify-content:space-between;margin-bottom:16px}
h1{font-size:20px;margin:0;font-weight:650}
.sub{color:var(--text2);font-size:13px}
.pill{display:inline-flex;align-items:center;gap:6px;font-size:13px;color:var(--text);border:1px solid var(--line);background:var(--surface);border-radius:999px;padding:3px 10px;white-space:nowrap}
.pill i{font-style:normal;font-weight:700}
.ok i{color:var(--good)} .off i{color:var(--bad)} .wait i{color:var(--warn)}
.old{filter:saturate(.3)}
.banner{display:none;margin:0 0 12px;padding:8px 12px;border:1px solid var(--bad);border-radius:8px;background:var(--surface);font-size:14px}
.banner.on{display:block}
.kpis{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(130px,100%),1fr));gap:10px;margin-bottom:14px}
.kpi{background:var(--surface);border:1px solid var(--line);border-radius:10px;padding:10px 14px}
.kpi b{display:block;font-size:26px;line-height:1.15;font-weight:650;font-variant-numeric:tabular-nums}
.kpi span{font-size:13px;color:var(--text2)}
.kpi .bad{color:var(--bad)}
section.card,.board{background:var(--surface);border:1px solid var(--line);border-radius:12px;padding:14px 16px}
h2{font-size:13px;font-weight:650;margin:0 0 10px;color:var(--text2);letter-spacing:.02em;text-transform:uppercase}
.share{display:flex;gap:2px;height:28px;border-radius:6px;overflow:hidden;background:var(--track)}
.share div{display:flex;align-items:center;justify-content:center;font-size:12px;font-weight:700;color:#0b0b0b;min-width:0;white-space:nowrap;overflow:hidden}
.share .none{flex:1;color:var(--text2)}
.legend{display:flex;flex-wrap:wrap;gap:4px 16px;margin-top:8px;font-size:13px;color:var(--text2)}
.sw{display:inline-block;width:10px;height:10px;border-radius:3px;margin-right:6px;vertical-align:-1px}
.boards{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(300px,100%),1fr));gap:12px;margin:14px 0}
.board.lost{border-style:dashed;background:var(--bg)}
.lost .duty b{color:var(--muted)}
.lost .meter div{opacity:.4}
.bh{display:flex;align-items:center;gap:8px;margin-bottom:2px}
h3{font-weight:650;font-size:16px;margin:0}
.bh .st{margin-left:auto}
.chip{color:var(--text2);font-size:13px;margin-bottom:10px}
.duty{display:flex;align-items:baseline;gap:8px}
.duty b{font-size:34px;font-weight:650;font-variant-numeric:tabular-nums;line-height:1}
.duty span{color:var(--text2);font-size:13px}
.meter{height:8px;background:var(--track);border-radius:4px;margin:8px 0 6px;overflow:hidden}
.meter div{height:100%;border-radius:4px;width:0}
.cap{display:flex;justify-content:space-between;gap:8px;font-size:12px;color:var(--muted);margin:10px 0 2px;font-variant-numeric:tabular-nums}
.spark{position:relative}
.spark svg{display:block;width:100%;height:56px;touch-action:pan-y;border-radius:4px}
.tip{position:absolute;top:-4px;pointer-events:none;background:var(--surface);color:var(--text);border:1px solid var(--line);border-radius:6px;padding:2px 7px;font-size:12px;white-space:nowrap;display:none;box-shadow:0 2px 8px rgba(0,0,0,.18);transform:translateX(-50%)}
dl{display:grid;grid-template-columns:auto 1fr;gap:3px 14px;margin:12px 0 0;font-size:13px}
dt{color:var(--text2)} dd{margin:0;text-align:right;font-variant-numeric:tabular-nums}
table{width:100%;border-collapse:collapse;font-size:13px}
th{text-align:left;font-weight:400;font-size:12px;color:var(--muted);padding:0 0 4px}
td{padding:4px 0;border-top:1px solid var(--line);vertical-align:top}
td:first-child,th:first-child{width:92px}
td:first-child{color:var(--muted);font-variant-numeric:tabular-nums}
footer{color:var(--muted);font-size:12px;margin-top:14px}
</style>
</head>
<body>
<main>
  <header>
    <div>
      <h1>Muster &middot; trio demo</h1>
      <div class="sub">Three ESP32s share one math task over ESP-NOW. Each answer sets a PWM duty on the board that computed it.</div>
    </div>
    <span id="conn" class="pill wait" role="status"><i aria-hidden="true">&#9680;</i><span>connecting</span></span>
  </header>
  <div id="banner" class="banner"></div>

  <div id="data">
  <div class="kpis">
    <div class="kpi"><b id="k-alive">-</b><span>boards alive</span></div>
    <div class="kpi"><b id="k-ok">-</b><span>calls completed</span></div>
    <div class="kpi"><b id="k-cps">-</b><span>calls per second</span></div>
    <div class="kpi"><b id="k-fail">-</b><span>calls failed</span></div>
    <div class="kpi"><b id="k-radio">-</b><span>radio send failures</span></div>
  </div>

  <section class="card">
    <h2>Who did the work</h2>
    <div id="share" class="share" aria-hidden="true"><div class="none">waiting for the lead&hellip;</div></div>
    <div id="legend" class="legend"></div>
  </section>

  <div id="boards" class="boards"></div>

  <section class="card">
    <h2>Cluster events</h2>
    <table><thead><tr><th scope="col">Lead uptime</th><th scope="col">Event</th></tr></thead><tbody id="log"><tr><td></td><td>nothing yet</td></tr></tbody></table>
  </section>
  </div>
  <footer id="foot">Updates every 0.5 s &middot; served by the lead</footer>
</main>
<script>
"use strict";
var CHIPS={0:"ESP32",1:"ESP32",2:"ESP32-C6",3:"ESP32-S3"}, SPAN=45000, POLL=500, GAP=2500;
var ROWS=["Tasks run on this board","Results seen by lead","Last task","Series value","Free heap","Uptime","Calls in flight / queued","Last result","Chip ID"];
var cards={}, fails=0, last=null, seen=0;   // last = newest state, seen = when it arrived
function $(id){return document.getElementById(id);}
function col(slot){return "var(--b"+(slot%4)+")";}
function dur(ms){var s=Math.floor(ms/1000),h=Math.floor(s/3600),m=Math.floor(s%3600/60);s%=60;return (h?h+":":"")+(h&&m<10?"0":"")+m+":"+(s<10?"0":"")+s;}
function us(v){return v>=1000?(v/1000).toFixed(1)+" ms":Math.round(v)+" µs";}
function pct(d){return Math.round(d/255*100);}
function esc(s){return String(s).replace(/[&<>"]/g,function(c){return "&#"+c.charCodeAt(0)+";";});}
// touch the DOM only on a real change, so selected text and screen readers are left alone
function text(e,s){s=String(s);if(e.textContent!==s)e.textContent=s;}
function html(e,s){if(e._h!==s){e._h=s;e.innerHTML=s;}}
function pill(e,cls,icon,label){e.className="pill "+cls;html(e,'<i aria-hidden="true">'+icon+"</i><span>"+label+"</span>");}

// A small line chart. pts = [time, value]; value null = no data, drawn as a gap.
var H=56,P=5;
function Spark(box,color,label,fmt,ymaxOf){
  var pts=[], at=null, W=240, ymax=1, now=0, me=this;
  box.innerHTML='<div class="cap"><span>'+label+', last 45 s</span><span class="r"></span></div><div class="spark"><svg tabindex="0" role="img">'+
    '<line x1="0" x2="100%" y1="'+(H-P)+'" y2="'+(H-P)+'" stroke="var(--line)"/><path fill="none" stroke="'+color+'" stroke-width="2" stroke-linejoin="round" stroke-linecap="round"/>'+
    '<g style="display:none"><line y1="0" y2="'+H+'" stroke="var(--muted)"/><circle r="4" fill="'+color+'" stroke="var(--surface)" stroke-width="2"/></g></svg><div class="tip"></div></div>';
  var svg=box.querySelector("svg"), g=svg.querySelector("g"), tip=box.querySelector(".tip");
  function X(t){return W-P-(now-t)/SPAN*(W-2*P);}
  function Y(v){return H-P-Math.min(v,ymax)/ymax*(H-2*P);}
  function show(){
    var p=null;
    if(at!==null)pts.forEach(function(q){if(q[1]!==null&&(!p||Math.abs(q[0]-at)<Math.abs(p[0]-at)))p=q;});
    g.style.display=p?"":"none"; tip.style.display=p?"block":"none";
    if(!p)return;
    var x=X(p[0]), l=g.firstChild, c=g.lastChild;
    l.setAttribute("x1",x);l.setAttribute("x2",x);c.setAttribute("cx",x);c.setAttribute("cy",Y(p[1]));
    tip.textContent=fmt(p[1])+"  ·  "+((now-p[0])/1000).toFixed(1)+" s ago";
    tip.style.left=Math.max(64,Math.min(W-64,x))+"px";
  }
  this.clear=function(){pts=[];};
  this.add=function(t,v){pts.push([t,v]);while(pts[0][0]<t-SPAN)pts.shift();me.draw(t);};
  this.draw=function(t){
    var d="", prev=null, vals=pts.filter(function(p){return p[1]!==null;}).map(function(p){return p[1];}), top=vals.length?Math.max.apply(null,vals):0;
    if(t)now=t;
    W=svg.clientWidth||W; ymax=ymaxOf(top);
    pts.forEach(function(p){
      if(p[1]===null){prev=null;return;}
      var join=prev&&p[0]-prev[0]<GAP;
      d+=(join?"L":"M")+X(p[0]).toFixed(1)+" "+Y(p[1]).toFixed(1)+(join?"":"h.1"); prev=p;
    });
    svg.querySelector("path").setAttribute("d",d);
    var range=vals.length?(ymax===255?"0–100%":"max "+fmt(top)):"no data yet";
    text(box.querySelector(".r"),range);
    svg.setAttribute("aria-label",label+", last 45 seconds, "+(vals.length?"now "+fmt(vals[vals.length-1])+", "+range:range));
    show();
  };
  function move(ev){at=now-(W-P-(ev.clientX-svg.getBoundingClientRect().left))/(W-2*P)*SPAN;show();}
  function hide(){at=null;show();}
  svg.addEventListener("pointermove",move);svg.addEventListener("pointerdown",move);
  ["pointerleave","pointercancel","blur"].forEach(function(n){svg.addEventListener(n,hide);});
  svg.addEventListener("keydown",function(ev){
    var d={ArrowLeft:-1,ArrowRight:1}[ev.key];
    if(ev.key==="Escape")hide();
    if(!d)return;
    ev.preventDefault();at=at===null?now:Math.max(now-SPAN,Math.min(now,at+d*1000));show();
  });
}

function makeCard(b){
  var root=document.createElement("section"), c={root:root}, color=col(b.slot);
  root.className="board";
  root.innerHTML=
   '<div class="bh"><span class="sw" style="background:'+color+';margin:0"></span><h3></h3><span class="pill st"></span></div>'+
   '<div class="chip"></div>'+
   '<div class="duty"><b></b><span>PWM duty on GPIO output</span></div>'+
   '<div class="meter"><div style="background:'+color+'"></div></div><div class="s1"></div><div class="s2"></div><dl>'+
   ROWS.map(function(r){return "<dt>"+r+"</dt><dd></dd>";}).join("")+'</dl>';
  $("boards").appendChild(root);
  c.dd=root.querySelectorAll("dd");
  c.s1=new Spark(root.querySelector(".s1"),color,"PWM duty",function(v){return pct(v)+"%";},function(){return 255;});
  c.s2=new Spark(root.querySelector(".s2"),color,"Time per task",us,function(m){return Math.max(1,m)*1.15;});
  return c;
}

function warnKpi(id,v){$(id).className=v?"bad":"";text($(id),(v?"⚠ ":"")+v);}

function update(s,now){
  var boards=s.boards, tot=0, lost=boards.length-s.alive;
  if(last&&s.t<last.t)for(var k in cards){cards[k].root.remove();delete cards[k];}   // the lead restarted: old history is meaningless
  last=s;
  text($("k-alive"),s.alive+" / "+boards.length);
  text($("k-ok"),s.ok);
  text($("k-cps"),s.cps.toFixed(1));
  warnKpi("k-fail",s.failed); warnKpi("k-radio",s.radio.txfail);
  if(boards.length<=1)pill($("conn"),"wait","◐","waiting for workers");
  else if(lost>0)pill($("conn"),"off","✕",lost+(lost>1?" boards":" board")+" lost");
  else pill($("conn"),"ok","✓","all boards up");

  boards.forEach(function(b){
    var c=cards[b.slot]||(cards[b.slot]=makeCard(b)), r=c.root, st=r.querySelector(".st");
    if(c.uid!==b.uid){c.uid=b.uid;c.s1.clear();c.s2.clear();}
    tot+=b.calls;
    r.classList.toggle("lost",!b.alive);
    text(r.querySelector("h3"),b.name);
    if(!b.alive)pill(st,"st off","✕","lost");
    else if(!b.lead&&b.age<0)pill(st,"st wait","◐","joined, no result yet");
    else pill(st,"st ok","✓","alive");
    text(r.querySelector(".chip"),(CHIPS[b.chip]||"ESP32")+" · node "+b.node+(b.cpu?" · "+b.cpu+" MHz":""));
    text(r.querySelector(".duty b"),pct(b.duty)+"%");
    r.querySelector(".meter div").style.width=pct(b.duty)+"%";
    var some=b.lead||b.age>=0;                       // a worker is only known through its results
    c.s1.add(now,b.alive&&some?b.duty:null);
    c.s2.add(now,b.alive&&b.calls?b.busy:null);
    [some?b.tasks:"–",b.calls,b.calls?us(b.busy)+" (avg "+us(b.avg)+")":"–",b.calls?b.val.toFixed(3):"–",
     some?(b.heap/1024).toFixed(1)+" KB":"–",some?dur(b.up):"–",b.inflight+" / "+b.queued,
     b.age<0?"–":(b.age/1000).toFixed(1)+" s ago",b.uid].forEach(function(v,i){text(c.dd[i],v);});
  });

  html($("share"),boards.map(function(b){
    var p=tot?b.calls/tot*100:0;
    return p?'<div style="flex:'+p.toFixed(2)+";background:"+col(b.slot)+'" title="'+esc(b.name)+": "+b.calls+' calls">'+(p>=9?Math.round(p)+"%":"")+"</div>":"";
  }).join("")||'<div class="none">no results yet</div>');
  html($("legend"),boards.map(function(b){
    return '<span><span class="sw" style="background:'+col(b.slot)+'"></span>'+esc(b.name)+" · "+b.calls+" calls ("+(tot?Math.round(b.calls/tot*100):0)+"%)</span>";
  }).join(""));
  html($("log"),s.log.slice().reverse().map(function(l){return "<tr><td>"+dur(l.t)+"</td><td>"+esc(l.m)+"</td></tr>";}).join("")||"<tr><td></td><td>nothing yet</td></tr>");
  text($("foot"),"Updates every 0.5 s · served by the lead · WiFi \""+s.ssid+"\", channel "+s.ch+" · lead up "+dur(s.t));
}

function problem(bad){
  var old=seen?" Showing the last data, "+dur(performance.now()-seen)+" old.":"";
  html($("banner"),(bad?"The lead answered, but its data could not be read. It may be busy or restarting.":"Cannot reach the lead. Check you are still on the <b>muster-trio</b> WiFi and the board has power.")+old+" Retrying&hellip;");
  $("banner").classList.add("on"); $("data").classList.toggle("old",!!seen);
  pill($("conn"),"off","✕",bad?"unreadable data":"lead unreachable");
}
function tick(){
  var ctl=new AbortController(), to=setTimeout(function(){ctl.abort();},1500), got=false;
  fetch("/api/state",{signal:ctl.signal,cache:"no-store"}).then(function(r){got=true;return r.json();}).then(function(s){
    seen=performance.now();update(s,seen);
    fails=0;$("banner").classList.remove("on");$("data").classList.remove("old");
  }).catch(function(e){
    console.warn(e);
    if(++fails>1)problem(got&&e.name!=="AbortError");
  }).then(function(){clearTimeout(to);setTimeout(tick,POLL);});   // the next request waits for this one to end
}
addEventListener("resize",function(){for(var k in cards){cards[k].s1.draw();cards[k].s2.draw();}});
tick();
</script>
</body>
</html>
)TRIOHTML";
