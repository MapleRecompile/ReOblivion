// The real game worker awaits one task at a time. Each pair has only
// one message and is released before the next frame can request a turn.
export async function musicPortTurn(Channel, enter) {
  const {port1,port2}=new Channel();
  try {
    await new Promise((resolve,reject)=>{
      port1.onmessage=()=>{enter();resolve();};
      port1.onmessageerror=()=>reject(Error('music task message failed'));
      port2.postMessage(null);
    });
  } finally {
    port1.close();
    port2.close();
  }
}
