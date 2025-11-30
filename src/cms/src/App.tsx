import { useEffect, useRef, useState } from "react"
import './App.css'

const SCALING_SPEED = 2.5;

declare global {
  interface Window {
    compileMarkDown: (md: string) => Promise<string>;
    printToDebug: (str: string) => Promise<void>;
  }
}

function App() {
  const dragable = useRef<HTMLDivElement>(null);
  const textBox = useRef<HTMLTextAreaElement>(null);
  const drag = useRef(false);

  const startX = useRef(0);
  const startWidth = useRef(0);
  const [width, setWidth] = useState<number>(800);
  const [text, setText] = useState<string>("Hello User! Put something here!");
  const [md, setMd] = useState<string>("...");

  useEffect(() => {
    const handleDown = (e: MouseEvent) => {
      drag.current = true;
      startX.current = e.clientX;
      startWidth.current = width
    };
    const handleUp = () => { drag.current = false; };
    const handleMove = (e: MouseEvent) => {
      if (!drag.current || !textBox.current) return;
      const diff = (e.clientX - startX.current) * SCALING_SPEED;
      setWidth(startWidth.current + diff);
    }

    if (!dragable || !dragable.current) return;
    dragable.current?.addEventListener('mousedown', handleDown);
    document.addEventListener('mouseup', handleUp);
    document.addEventListener('mousemove', handleMove);

    return () => {
      dragable.current?.removeEventListener('mousedown', handleDown);
      document.removeEventListener('mouseup', handleUp);
      document.removeEventListener('mousemove', handleMove);
    }
  }, [width])

  useEffect(() => {
    if (!window.compileMarkDown) {
      setMd(text)
      return
    };
    const res = window.compileMarkDown(text);
    res.then((value) => {
      setMd(value)
      window.printToDebug(value);
    });
    return () => { Promise.reject(res) };
  }, [text])

  return (
    <div className="w-[100vw] h-[100vh] bg-slate-950">
      <div className="h-full w-full flex flex-row text-white py-5 px-8">
        <div className="min-w-[10vw] w-full flex flex-row gap-2" style={{ width: `${width}px` }}>
          <div>
            {text.split("\n").map((_, i) => (<p className="text-gray-500" key={`line-num${i + 1}`}>{i + 1}）</p>))}
          </div>
          <textarea className="w-full h-full resize-none" ref={textBox} onChange={(e) => { setText(e.currentTarget.value) }} value={text} />
        </div>
        <div className="h-full w-[4px] cursor-col-resize z-99 mx-3 shadow-white shadow-xs" ref={dragable} />
        <div className="w-full h-full bg-white text-black" dangerouslySetInnerHTML={{ __html: md }}>
        </div>
      </div>
    </div>
  )
}

export default App
