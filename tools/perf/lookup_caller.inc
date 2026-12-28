        // Original CALL has committed its stack writes and dynamic target.
        // Only link the measured destination, keeping precise budget exits.
        if (c->eip==0x6dff70u && left>=5) {
            --left;
            prev=0x6dff70u;
            hot_006dff70(c);
            if (reob_fault) return true;
            if (c->eip==0x6dff83u) {
                if (lookup_hit(c,left,prev)) ++caller_counts[0];
                else {
                    // Stay inside the same region on the slow path. A raw
                    // trap must see the same previous site as before.
                    ++caller_counts[2];
                    --left;
                    hot_006dff83(c);
                    prev=0x6dff83u;
                    if (reob_fault || c->eip!=0x6dffb2u) return true;
                    --left;
                    hot_006dffb2(c);
                    prev=0x6dffb2u;
                    if (reob_fault || c->eip!=0x6dffbfu) return true;
                    --left;
                    hot_006dffbf(c);
                    prev=0x6dffbfu;
                    if (reob_fault || c->eip!=0x6dffc3u) return true;
                    --left;
                    hot_006dffc3(c);
                    prev=0x6dffc3u;
                }
            } else if (c->eip==0x6dffc3u) {
                --left;
                hot_006dffc3(c);
                prev=0x6dffc3u;
                ++caller_counts[1];
            } else return true;
            if (!left || reob_fault) return true;
        } else ++caller_counts[3];
