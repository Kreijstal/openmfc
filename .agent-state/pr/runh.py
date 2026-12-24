# run.py FILE.cpp ref|our [seconds] : builds a probe or client against the public headers, runs it (OUT= name of the folder)
import sys,subprocess,os,pathlib,shutil
S='/tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad'; sys.path.insert(0,S+'/master/phase4/scripts'); sys.dont_write_bytecode=True
import build_msvc as b
src=pathlib.Path(sys.argv[1]).resolve(); ref=sys.argv[2]=='ref'; sec=sys.argv[3] if len(sys.argv)>3 else '45'; sdk=pathlib.Path(S+'/tc/msvc-dl')
fl,libs=b.compile_flags(sdk,'clang-cl'); fl=[f for f in fl if not f.startswith(('/DOPENMFC','/FI')) and f not in('/I'+str(b.ROOT/'include'),'/I'+str(b.ROOT/'phase4/src'))]
m=b.latest(sdk/'VC/Tools/MSVC')/'atlmfc'; fl+=['/I'+str(m/'include'),'/D_AFXDLL','/w']; libs.append(m/'lib/x64')
d=pathlib.Path(S+'/pr/'+os.environ.get('OUT','x_'+src.stem+'_'+sys.argv[2])); d.mkdir(exist_ok=True)
for p in ['Microsoft.VC*.CRT/*.dll']+(['Microsoft.VC*.MFC/mfc140u.dll'] if ref else []):
    for l in (sdk/'VC/Redist/MSVC').glob('*/x64/'+p):
        if not (d/l.name).exists(): shutil.copy2(l,d/l.name)
if not ref:
    for x in('openmfc.dll','openmfc.lib'): shutil.copy2(S+'/dev/vt/'+x,d/x)
o=d/(src.stem+'.obj'); e=d/(src.stem+'.exe')
env=dict(os.environ,PATH=S+'/tc/bin:'+os.environ['PATH'],CL='/D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH',XDG_RUNTIME_DIR='/run/user/0',WINEPREFIX=S+('/wp-probe' if ref else '/wp-probe2'),WINEDEBUG=os.environ.get('WD','-all'),WINEDLLOVERRIDES='msvcp140,vcruntime140,vcruntime140_1,mfc140u=n;mscoree,mshtml=')
for a in((pathlib.Path(S+'/pr/veh.cpp'),d/'veh.obj'),(src,o)):
    if subprocess.run(b.compile_command(a[0],a[1],'clang-cl',fl),cwd=d,env=env).returncode: sys.exit('does not build')
if subprocess.run(['lld-link','/nologo','/subsystem:console','/out:'+str(e),*['/libpath:'+str(p) for p in libs],str(o),str(d/'veh.obj'),*'uxtheme.lib ws2_32.lib wininet.lib kernel32.lib user32.lib gdi32.lib comctl32.lib comdlg32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib advapi32.lib gdiplus.lib oleacc.lib msimg32.lib shlwapi.lib odbc32.lib winspool.lib'.split(),'mfc140u.lib' if ref else 'openmfc.lib','atls.lib'],cwd=d,env=env).returncode: sys.exit('does not link')
sys.stdout.flush(); r=subprocess.run(['timeout','-s','KILL',sec,'xvfb-run','-a','wine',str(e)],cwd=d,env=env,stderr=subprocess.STDOUT); print('exit',r.returncode); subprocess.run(['pkill','-9','-f',str(e)])
