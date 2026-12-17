export type LobbyPolicy={
  maxSize:number;
  publicRooms:boolean;
  revision:string;
  queues:{id:string;teams:number;teamSize:number;mode:string}[];
};

export function roomSizeValid(size:number){
  return Number.isInteger(size)&&size>=2&&size<=64;
}

export function readLobby(raw:unknown):LobbyPolicy{
  const p=raw as LobbyPolicy;
  if(!p||typeof p.revision!=='string'||!p.revision||
    typeof p.publicRooms!=='boolean'||(p.maxSize===0?p.publicRooms:!roomSizeValid(p.maxSize))||
    !Array.isArray(p.queues)||!p.queues.every(q=>q&&typeof q.id==='string'&&q.id&&
      typeof q.mode==='string'&&Number.isInteger(q.teams)&&Number.isInteger(q.teamSize)&&
      q.teams>=1&&q.teamSize>=1&&q.teams*q.teamSize<=64)){
    throw Error('Could not read the lobby configuration. Reload to try again.');
  }
  return p;
}

export function lobbyWrite(policy:LobbyPolicy,maxSize:number,publicRooms:boolean){
  if(!roomSizeValid(maxSize))throw Error('Choose a whole number from 2 to 64.');
  return {maxSize,publicRooms,expectedRevision:policy.revision};
}

export function queueCapacity(maxSize:number,teamSize:number){
  return roomSizeValid(maxSize)?Math.min(maxSize,teamSize):0;
}
