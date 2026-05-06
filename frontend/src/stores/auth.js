import { defineStore } from 'pinia'
import { ref } from 'vue'

export const useAuthStore = defineStore(
  'auth',
  () => {
    const username = ref('')
    const pin = ref('')

    return { username, pin }
  },
  { persist: true },
)



