# Total Appeal of A String

| Field | Value |
|-------|-------|
| **Platform** | LeetCode |
| **Difficulty** | Hard |
| **Language** | cpp |
| **Solved On** | December 24, 2026 |
| **Link** | [View Problem](https://leetcode.com/problems/total-appeal-of-a-string/) |
| **Runtime** | 3 ms |
| **Memory** | 13.9 MB |

## Problem Description

<p>The <b>appeal</b> of a string is the number of <strong>distinct</strong> characters found in the string.</p>

<ul>
	<li>For example, the appeal of <code>"abbca"</code> is <code>3</code> because it has <code>3</code> distinct characters: <code>'a'</code>, <code>'b'</code>, and <code>'c'</code>.</li>
</ul>

<p>Given a string <code>s</code>, return <em>the <strong>total appeal of all of its <strong>substrings</strong>.</strong></em></p>

<p>A <strong>substring</strong> is a contiguous sequence of characters within a string.</p>

<p>&nbsp;</p>
<p><span class="float-right -my-0.5 ml-2 inline-flex select-none items-center" data-example-lang-controls=""><span role="group" class="inline-flex h-6 items-center rounded-sd-md bg-sd-muted p-0.5" data-example-lang-toggle=""><button type="button" aria-pressed="true" class="h-5 max-w-[10rem] truncate whitespace-nowrap rounded-sd-sm border px-2 text-xs font-normal leading-none border-sd-border bg-sd-background text-sd-foreground">Original</button><button type="button" aria-pressed="false" class="h-5 max-w-[10rem] truncate whitespace-nowrap rounded-sd-sm border px-2 text-xs font-normal leading-none border-transparent text-sd-muted-foreground hover:text-sd-foreground">C++</button></span></span><strong class="example">Example 1:</strong></p>

<pre><strong>Input:</strong> s = "abbca"
<strong>Output:</strong> 28
<strong>Explanation:</strong> The following are the substrings of "abbca":
- Substrings of length 1: "a", "b", "b", "c", "a" have an appeal of 1, 1, 1, 1, and 1 respectively. The sum is 5.
- Substrings of length 2: "ab", "bb", "bc", "ca" have an appeal of 2, 1, 2, and 2 respectively. The sum is 7.
- Substrings of length 3: "abb", "bbc", "bca" have an appeal of 2, 2, and 3 respectively. The sum is 7.
- Substrings of length 4: "abbc", "bbca" have an appeal of 3 and 3 respectively. The sum is 6.
- Substrings of length 5: "abbca" has an appeal of 3. The sum is 3.
The total sum is 5 + 7 + 7 + 6 + 3 = 28.
</pre>

<p><strong class="example">Example 2:</strong></p>

<pre><strong>Input:</strong> s = "code"
<strong>Output:</strong> 20
<strong>Explanation:</strong> The following are the substrings of "code":
- Substrings of length 1: "c", "o", "d", "e" have an appeal of 1, 1, 1, and 1 respectively. The sum is 4.
- Substrings of length 2: "co", "od", "de" have an appeal of 2, 2, and 2 respectively. The sum is 6.
- Substrings of length 3: "cod", "ode" have an appeal of 3 and 3 respectively. The sum is 6.
- Substrings of length 4: "code" has an appeal of 4. The sum is 4.
The total sum is 4 + 6 + 6 + 4 = 20.
</pre>

<p>&nbsp;</p>
<p><strong>Constraints:</strong></p>

<ul>
	<li><code>1 &lt;= s.length &lt;= 10<sup>5</sup></code></li>
	<li><code>s</code> consists of lowercase English letters.</li>
</ul>


##  Top Community Optimal Approach

<details>
<summary>Click to expand</summary>

**Title**: || CPP ||💡Dynamic Programming, Explained Thought process. O(n) solution
**Author**: [@LikeTheSun14](https://leetcode.com/LikeTheSun14/)
**Upvotes**: 18 👍
**Link**: [View Original Post](https://leetcode.com/problems/total-appeal-of-a-string/solutions/3708693/)

---

# Intuition
<!-- Describe your first thoughts on how to solve this problem. -->
As latin alphabets contains only 26 character, its always possible that question asked about the unique characters or property based on it. first thought was storing the frequency in prefix vector and processing it.
This comment helped me a lot to come up with current approach
[Comment by cursydd ](https://leetcode.com/problems/total-appeal-of-a-string/description/comments/1802971)
  
# Approach
<!-- Describe your approach to solving the problem. -->
Since we are asked to find the appeal for all substring we can\'t traverse trough all the substring and sum up their appeals.
As it would have O(n^2) or higher time complexity.
which will definitely give TLE for n = 1e5;

So i tried to calculate the way we count the number of substring endings at index i. that would be i+1;
and we can calculate all of them in single pass.

I tried above concept with appeal, i.e. total appeal of all the substrings ending at ith index.
lets look at dry run of following two strings.
it will help you understand the dp transition states;

```
example 1:
s = "abcd"

Index:       0   1   2    3
Substrings:  a  ab  abc  abcd
             1   b   bc   bcd
                 3    c    cd
                      6     d
                           10 
```

   appeal at i = 1  -> 3= 1(pre index appeal) + (1+1)
   appeal at i = 2  -> 6= 3(pre index appeal) + (2+1)
   appeal at i = 3  -> 10= 6(pre index appeal) + (3+1)


``` 
    if(ith character has no previous occurance)
     cur appeal (at ith index) = appeal of previous index + ( index +1) 
```
total appeal = 1+3+6+10;

example 2:
s = "abcdb"
```
Index:       0   1   2     3    4
Substrings:  a  ab  abc  abcd  abcdb (string has extra b)
             1   b   bc   bcd   bcdb (string has extra b)
                 3    c    cd    cdb
                      6     d     db
                           10      b
                                  13 

``` 
   appeal at i = 4 -> 10 + (4+1) - ( extra repeating characters).
    **This extra characters  will be number of the substrings that are ending at the last occurance index ( i.e. last occurance +1 ),
as they already contains current character**


  ``` 
if(ith character has previous occurance)
 cur appeal (at ith index) = appeal of previous index + ( index +1) - (last occurance index +1)
```
# Summary
```
dp[i]  = dp[i-1] +(i +1) - ( last_occ[s[i]] +1)
```
and As our current Dp state only depends on previous State,
we can use two variables, Pre_appeal and Cur_appeal to obtain
the answer with constant space complexity.
we have initialized last_occ with -1,
When there are no previous occurance ( last_occ[s[i]] +1 ) turns to zero.

# Complexity
- Time complexity:
<!-- Add your time complexity here, e.g. $$O(n)$$ -->
**O(n)**

- Space complexity:
<!-- Add your space complexity here, e.g. $$O(n)$$ -->
**O(1)** As we use constat space of 26 integers.

# Code

```
class Solution {
public:
    long long appealSum(string &s) {
        int n = s.size();
        vector<int> last_occ(26 ,-1 );
    long ans = 0;
    int pre_appeal = 0 ; 
        for(int i = 0; i < n; i++)
        {
            int cur_appeal = 0;
            cur_appeal = pre_appeal + (i +1)  - ( last[s[i] - \'a\'] +1);
            ans += cur_appeal;
            last_occ[s[i] - \'a\'] = i;
            pre_appeal = cur_appeal;
        }
        return ans;
    }
};
```
**Please Upvote if you found this helpful**


</details>
