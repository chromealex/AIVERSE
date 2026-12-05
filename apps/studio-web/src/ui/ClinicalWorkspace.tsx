import { useId, useState, type ReactNode } from 'react';
import { Activity, PanelRightClose, PanelRightOpen } from 'lucide-react';
import { StudioButton } from './StudioUI';
import './MedicalFields.css';
import './ClinicalWorkspace.css';

type Props = {
  title: string;
  source: string;
  className?: string;
  children: ReactNode;
  inspector: ReactNode;
  inspectorLabel: string;
  inspectorToggle?: [string,string];
  timeline?: ReactNode;
  notice?: ReactNode;
};

export function ClinicalWorkspace({title,source,className='',children,inspector,inspectorLabel,inspectorToggle,timeline,notice}:Props) {
  const [expanded,setExpanded]=useState(true);
  const id=useId();
  const Icon=expanded?PanelRightClose:PanelRightOpen;
  const mac=!!window.webkit?.messageHandlers?.aiverse&&!window.__aiverseLinux;
  return <section data-mac-window={mac||undefined} className={'clinical-workspace '+className} aria-label={title}>
    <header className="clinical-header">
      <span className="clinical-brand"><Activity size={16} aria-hidden/>Medical SDK</span>
      <strong>{title}</strong>
      <span className="clinical-source">{source}</span>
      <StudioButton size="sm" aria-controls={id} aria-expanded={expanded} onClick={()=>setExpanded(!expanded)}>
        <Icon size={15} aria-hidden/>{inspectorToggle?.[expanded?1:0]??(expanded?'Hide':'Show')} {inspectorLabel}
      </StudioButton>
    </header>
    {notice}
    <div className={'clinical-body'+(expanded?'':' clinical-wide')}>
      <div className="clinical-content medical-fields">{children}</div>
      <aside id={id} aria-label={inspectorLabel} hidden={!expanded}>
        <div className="medical-fields">{inspector}</div>
      </aside>
    </div>
    {timeline&&<footer className="clinical-timeline">{timeline}</footer>}
  </section>;
}
