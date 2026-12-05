import {defineConfig} from 'vite';
import react from '@vitejs/plugin-react';
import {resolve} from 'node:path';

export default defineConfig({
  plugins:[react(),{name:'studio-host-bridge',enforce:'pre',
    resolveId(id){if(id==='../bridge'||id==='./bridge')return resolve('src/medical-sdk/host.ts');}
  }],
  define:{'process.env.NODE_ENV':'"production"'},
  build:{outDir:'medical-dist',lib:{entry:'src/medical-sdk/entry.tsx',formats:['es'],fileName:()=> 'panel.js',cssFileName:'panel'}}
});
