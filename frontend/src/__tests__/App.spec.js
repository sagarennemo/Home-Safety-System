import { test, describe, it, expect } from 'vitest'

import { mount } from '@vue/test-utils'
import App from '../App.vue'

test('app mounts', () => {
    const wrapper = mount(App)
    expect(wrapper.exists()).toBe(true)
  })

